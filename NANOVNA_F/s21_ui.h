/* Separate forward transmission workspace. Included in dt_ui.c for enabled targets. */
#include "../vna_modules/rf_toolbox/rf_capabilities.h"
static struct {
  freq_t lo,hi;
  uint16_t n,mk;
  uint8_t slot,phase,have,step,busy,calibrated;
  const char *msg;
#if RF_CAP_FILTER_UI
  uint8_t filter,filter_type; /* 0 ordinary chart; 1..4 filter pages; AUTO default */
#endif
} T21;
/* measured[0] remains exclusively S11. measured[1] is unused by F1 S11;
 * it holds the last complete S21 sweep OR the pending isolation reference.
 * The upper part of spi_buffer is borrowed only during synchronous acquisition
 * and Flash save. Rendering must not occur between acquisition and consumption.
 * s21_write_slot uses the first 8192 bytes, so the two workspaces never overlap.
 * The buffer is 4-byte aligned; the F1 build uses -fno-strict-aliasing. */
#define S21_LIVE (measured[1])
#define S21_SCAN ((float (*)[2])((uint8_t *)spi_buffer + S21_SLOT_BYTES))
_Static_assert(S21_SLOT_BYTES % _Alignof(float) == 0,"S21 scratch alignment");
_Static_assert(sizeof spi_buffer >= S21_SLOT_BYTES + sizeof measured[1],"S21 scratch capacity");
/* Diagnostic A/B: pause background reflection sweeps in S21 menus only.
 * No receiver changes. Explicit S21 calibration still calls dt_s21_scan. */
static bool dt_s21_idle_view(void) {
  return U.view==V_S21_SETUP || U.view==V_S21_CAL ||
    (U.view==V_KEYPAD && U.kp_target>=2) ||
    (U.view==V_HELP && (U.help_from==V_S21_SETUP || U.help_from==V_S21_CHART));
}
static void dt_s21_open(void) {
  if (!T21.n) { T21.lo=1000000; T21.hi=30000000; T21.n=101; T21.mk=50; }
  T21.msg=NULL; dt_go(V_S21_SETUP,0);
}
static void dt_render(void);
static void dt_s21_reset(void) { T21.have=0; T21.mk=T21.n/2; T21.msg=NULL; U.dirty=true; }
static const s21_meta_t *dt_s21_cover(void) {
  const s21_meta_t *m=s21_get(T21.slot);
#ifdef DT_FV3_TOOLBOX
  return m && m->lo==T21.lo && m->hi==T21.hi && m->points==T21.n &&
    rf_fv3_exact_grid(T21.lo,T21.hi,T21.n,rf_v3_lmx()) ? m : NULL;
#elif defined(DT_FV2D_TOOLBOX)
  return m && m->lo==T21.lo && m->hi==T21.hi && m->points==T21.n && rf_uniform_step(T21.lo,T21.hi,T21.n) ? m : NULL;
#else
  return m && m->lo<=T21.lo && m->hi>=T21.hi ? m : NULL;
#endif
}
static freq_t dt_s21_freq(unsigned i) { return rf_grid_hz(T21.lo,T21.hi,T21.n,i); }
static bool dt_s21_scan(float dst[][2], uint32_t nsamp, bool interrupt, const s21_meta_t *m) {
#ifdef DT_FV3_TOOLBOX
  if(!rf_fv3_exact_grid(T21.lo,T21.hi,T21.n,rf_v3_lmx())) {
    T21.msg=rf_v3_lmx()?"Use uniform Hz spacing":"MAX: use uniform 10 kHz steps"; return false;
  }
#elif defined(DT_FV2D_TOOLBOX)
  if(!rf_grid_valid(T21.lo,T21.hi,T21.n,RF_FV2_MIN_HZ,RF_FV2_MAX_HZ,SWEEP_POINTS_MIN,SWEEP_POINTS_MAX) ||
     !rf_uniform_step(T21.lo,T21.hi,T21.n)) { T21.msg="Use uniform Hz spacing"; return false; }
#endif
  const properties_t *p=(const properties_t *)SLOT_ADDR(T21.slot);
  for (unsigned i=0;i<T21.n;i++) {
    freq_t f=dt_s21_freq(i); cf_t z;
    rf_set_freq(f);
    if (!rf_measure_s21(&z,nsamp) || !rf_complex_valid(z.re,z.im)) { T21.msg="Receiver / reference error"; return false; }
    float raw[2]={z.re,z.im};
    if (m) {
      float iso[2],tr[2];
      if (m->lo==T21.lo && m->hi==T21.hi && m->points==T21.n) {
        memcpy(iso,p->_cal_data[S21_ISO][i],sizeof iso);
        memcpy(tr,p->_cal_data[S21_TRACK][i],sizeof tr);
      } else {
        if (!s21_interp(p->_cal_data[S21_ISO],m->points,m->lo,m->hi,f,iso) ||
            !s21_interp(p->_cal_data[S21_TRACK],m->points,m->lo,m->hi,f,tr)) {
          T21.msg="Recalibrate on this frequency grid"; return false;
        }
      }
      if (!s21_correct(raw,iso,tr,dst[i])) { T21.msg="Invalid calibration"; return false; }
#ifdef DT_FV3_TOOLBOX
      /* Receiver convention is mirrored; correct AFTER ISO/THRU. */
      dst[i][1]=-dst[i][1];
#elif defined(DT_FV2D_TOOLBOX)
      if(fv2d_mirror) dst[i][1]=-dst[i][1];
#endif
    } else { dst[i][0]=z.re; dst[i][1]=z.im; }
    if (interrupt) { input_poll(); if (operation_requested) return false; }
  }
  return true;
}
static bool dt_s21_sweep(bool interrupt) {
  const s21_meta_t *m=dt_s21_cover();
  T21.msg=NULL;
  if (!dt_s21_scan(S21_SCAN,NSAMP_SWEEP,interrupt,m)) {
    if (T21.msg) { T21.have=0; U.dirty=true; }
    return false;
  }
  memcpy(S21_LIVE,S21_SCAN,T21.n*sizeof S21_LIVE[0]);
  T21.calibrated=m!=NULL; T21.have=1;
  return true;
}
static void dt_s21_cal_begin(void) {
#if RF_CAP_FILTER_UI
  T21.filter=0;
#endif
  T21.have=0;
  memset(S21_LIVE,0,sizeof S21_LIVE);
  T21.step=0; T21.busy=0; T21.msg=NULL; dt_go(V_S21_CAL,0);
}
static void dt_s21_cal_measure(void) {
  if (T21.busy || T21.step>=2) return;
  T21.busy=1; T21.msg=NULL; dt_render();
  /* ISO first, then THRU. Never change the old record until both are valid. */
  memset(S21_SCAN,0,sizeof S21_LIVE);
  bool ok=dt_s21_scan(S21_SCAN,NSAMP_CAL,false,NULL);
  T21.busy=0;
  if (!ok) { U.dirty=true; return; }
  if (!T21.step) { memcpy(S21_LIVE,S21_SCAN,sizeof S21_LIVE); T21.step=1; }
  else {
    for (unsigned i=0;i<T21.n;i++) {
      float *v=S21_SCAN[i], *iso=S21_LIVE[i];
      v[0]-=iso[0]; v[1]-=iso[1];
      /* Catch absent thru and reject weak tracking versus measured leakage. */
      float d=s21_power(v), leak=s21_power(iso);
      if (!isfinite(d) || d<1e-10f || d<4*leak) {
        T21.msg="Weak THRU: check cable / loads"; U.dirty=true; return;
      }
    }
    s21_meta_t m={S21_MAGIC,T21.lo,T21.hi,T21.n,0};
    if (s21_write_slot(T21.slot,&m,S21_SCAN,S21_LIVE)) {
      T21.msg="Flash save failed. Retry THRU."; U.dirty=true; return;
    }
    T21.step=2; T21.have=0; T21.msg="Saved and verified";
  }
  U.dirty=true;
}
#if RF_CAP_FILTER_UI
#include "filter_ui.h"
#endif
static void dt_s21_model(void) {
  static char a[24],b[24],c[16],d[16];
  const s21_meta_t *m=dt_s21_cover();
  M.z75=0; M.cal=m?1:0;
  if (U.view==V_S21_SETUP) {
    M.screen=DT_SCR_LIST; M.title="S21 SETUP";
    M.items[0]=(dt_item_t){.label="Start",.value=a}; dt_fmt_freq(a,T21.lo);
    M.items[1]=(dt_item_t){.label="Stop",.value=b}; dt_fmt_freq(b,T21.hi);
    M.items[2]=(dt_item_t){.label="Points",.value=c}; dt_fmt_uint(c,T21.n);
    M.items[3]=(dt_item_t){.label="Cal slot",.value=d}; dt_fmt_uint(d,T21.slot+1);
    M.items[4]=(dt_item_t){.label="Recall range",.value=s21_get(T21.slot)?"Saved":"Empty"};
    M.items[5]=(dt_item_t){.label="Calibrate S21",.value=m?"OK":"Needed",.value_good=m!=NULL};
    M.items[6]=(dt_item_t){.label="Live chart",.value="dB / phase"};
    M.n_items=7;
#if RF_CAP_FILTER_UI
    fc_uint_unit(a,T21.lo," Hz"); fc_uint_unit(b,T21.hi," Hz");
    M.items[7]=(dt_item_t){.label="Filter Check",.value="Open"};
    M.items[8]=(dt_item_t){.label="Filter type",.value=fc_mode_name(T21.filter_type)};
    M.n_items=9;
#endif
#ifdef DT_FV3_TOOLBOX
    M.note=T21.msg?T21.msg:!rf_fv3_exact_grid(T21.lo,T21.hi,T21.n,rf_v3_lmx())?
      (rf_v3_lmx()?"Choose uniform Hz spacing":"MAX: choose uniform 10 kHz steps"):
      "Calibrate this exact grid; 50 ohm loads, then THRU.";
#elif defined(DT_FV2D_TOOLBOX)
    M.note=T21.msg?T21.msg:!rf_uniform_step(T21.lo,T21.hi,T21.n)?"Choose uniform Hz spacing":"Calibrate this exact grid; 50 ohm loads, then THRU.";
#else
    M.note=T21.msg?T21.msg:"Choose a range and slot. Calibrate with both ports at 50 ohms, then connect your device.";
#endif
    dt_set_keys("BACK","UP","DOWN","OPEN");
  } else if (U.view==V_S21_CAL) {
    M.screen=DT_SCR_S21_CAL; M.title="S21 CALIBRATE"; M.cal=-1;
    M.cal_step=T21.step; M.cal_busy=T21.busy; M.cal_warn=T21.msg && T21.step<2;
    M.cal_lo=T21.lo; M.cal_hi=T21.hi; M.cal_points=T21.n; dt_fmt_uint(d,T21.slot+1); M.cal_name=d;
    M.items[0]=(dt_item_t){.label="1. ISOLATION",.value=T21.step>0?"DONE":"NEXT",.value_good=T21.step>0};
    M.items[1]=(dt_item_t){.label="2. THRU",.value=T21.step>1?"DONE":T21.step==1?"NEXT":NULL,.value_good=T21.step>1};
    M.n_items=2; M.sel=0xff;
    M.note=T21.busy?"Measuring...":T21.msg?T21.msg:T21.step==0?"Fit a 50 ohm load to EACH port. Keep the ports separate. Press MEASURE.":"Remove loads. Connect PORT 1 to PORT 2 with the thru cable. Press MEASURE.";
    dt_set_keys("BACK",T21.step==2?"CHART":T21.busy?NULL:"MEASURE",NULL,NULL);
  } else {
    M.screen=DT_SCR_CHART; M.title=T21.phase?"S21 PHASE":"S21 LOGMAG";
    M.chart=T21.phase?DT_CHART_S21_PHASE:DT_CHART_S21_DB;
    M.f0=T21.lo; M.f1=T21.hi; M.cal=T21.have?T21.calibrated:m!=NULL;
    M.note=T21.msg?T21.msg:!T21.have?"Sweeping...":T21.calibrated?"50 ohm | Forward transmission":"RAW | No S21 calibration";
    if (T21.have) {
      M.chart_n=T21.n; M.mk=T21.mk; M.mk_f=dt_s21_freq(T21.mk);
      for (unsigned i=0;i<T21.n;i++) {
        float *v=S21_LIVE[i]; float p=s21_power(v);
#if RF_CAP_FILTER_UI
        if(T21.filter && (!isfinite(p)||!isfinite(v[0])||!isfinite(v[1]))) {
          M.chart_n=0; M.note="Invalid S21 data"; break;
        }
#endif
        M.ca[i]=10*log10f(fmaxf(p,1e-16f));
        M.cb[i]=atan2f(v[1],v[0])*180.0f/VNA_PI;
      }
    }
    dt_set_keys("SETUP",DT_KEY_DOWN,DT_KEY_UP,T21.phase?"MAG":"PHASE");
#if RF_CAP_FILTER_UI
    if(T21.filter==1)fc_graph_model();
    else if(T21.filter>=2)fc_result_page();
#endif
  }
}
static void dt_s21_setup_select(void) {
  switch (U.sel) {
  case 0: case 1:
    U.kp_target=2+U.sel; U.kp[0]=0; U.kp_err=NULL; dt_go(V_KEYPAD,0); break;
  case 2: T21.n=T21.n==21?51:T21.n==51?101:T21.n==101?201:21; dt_s21_reset(); break;
  case 3: T21.slot=(T21.slot+1)%SAVEAREA_MAX; dt_s21_reset(); break;
  case 4: { const s21_meta_t *m=s21_get(T21.slot); if (m) { T21.lo=m->lo; T21.hi=m->hi; T21.n=m->points; dt_s21_reset(); } else { T21.msg="No S21 calibration in this slot"; U.dirty=true; } break; }
  case 5: dt_s21_cal_begin(); break;
  case 6:
#if RF_CAP_FILTER_UI
    T21.filter=0;
#endif
    dt_s21_reset(); dt_go(V_S21_CHART,0); break;
#if RF_CAP_FILTER_UI
  case 7:
    if(T21.n<2 || T21.hi<=T21.lo || T21.hi-T21.lo<(freq_t)(T21.n-1u)){T21.msg="Widen span or reduce points";U.dirty=true;break;}
    T21.filter=1; T21.phase=0; dt_s21_reset(); dt_go(V_S21_CHART,0); break;
  case 8:
    T21.filter_type=(T21.filter_type+1)%FC_TYPE_COUNT; U.dirty=true; break;
#endif
  }
}
static void dt_s21_move(int dir) {
#if RF_CAP_FILTER_UI
  if(T21.filter>=2)return;
#endif
  int n=(int)T21.mk+dir; if (n>=0 && n<T21.n) T21.mk=n;
  U.dirty=true;
}
static void dt_s21_toggle(void) {
#if RF_CAP_FILTER_UI
  if(T21.filter){T21.filter=T21.filter==4?1:T21.filter+1;U.dirty=true;return;}
#endif
  T21.phase=!T21.phase; U.dirty=true;
}
