/* TDR Auto: up to three calibrated snapshots, no writes to SOL slots. */
#include "tdr_math.h"
enum { TDR_HF, TDR_VHF, TDR_ULTRA, TDR_BANDS };
static struct {
  struct { float db[TDR_BINS], range, resolution; uint8_t valid, mk; } curve[TDR_BANDS];
  float vf, zlo, zhi;
  uint16_t zn; /* nonzero: measured[1] owns the selected calibrated S11 snapshot */
  uint8_t view;
  const char *msg;
} TD;
_Static_assert(TDR_BINS<=DT_CHART_MAX && TDR_BINS<=255,"TDR chart capacity");
static float dt_tdr_vf(void) {
  int v=dt_vf_hh();
  return dt_vf_on() && v>=DT_VF_MIN ? v/100.0f : dt_coax[DT_COAX_IDX].vf;
}
/* Exact, verified, user SOL grids only. No interpolation or starter SOL. */
static const properties_t *dt_tdr_sol(unsigned band) {
  const bool wide=band==TDR_ULTRA;
  const properties_t *p=get_properties(wide?DT_TDR_WIDE_SLOT:dt_cal_ranges[band].slot);
  freq_t lo=wide?DT_TDR_WIDE_LO:dt_cal_ranges[band].lo;
  freq_t hi=wide?DT_TDR_WIDE_HI:dt_cal_ranges[band].hi;
  const unsigned sol=CALSTAT_APPLY|CALSTAT_ED|CALSTAT_ES|CALSTAT_ER;
  if (!p || (p->_cal_status&sol)!=sol || p->_reserved==DT_CAL_STARTER ||
      p->_cal_frequency0!=lo || p->_cal_frequency1!=hi ||
      p->_cal_sweep_points<SWEEP_POINTS_MIN || p->_cal_sweep_points>SWEEP_POINTS_MAX ||
#ifdef DT_FV3_TOOLBOX
      !rf_fv3_exact_grid(p->_cal_frequency0,p->_cal_frequency1,p->_cal_sweep_points,rf_v3_lmx())) return NULL;
#else
      !rf_uniform_step(p->_cal_frequency0,p->_cal_frequency1,p->_cal_sweep_points)) return NULL;
#endif
  return p;
}
static void dt_tdr_open(void) {
  for(unsigned b=0;b<TDR_BANDS;b++) TD.curve[b].valid=0;
  TD.zn=0; TD.msg=NULL; dt_go(V_TDR_SETUP,0);
}
static unsigned dt_tdr_acquire(unsigned band) {
  const properties_t *p=dt_tdr_sol(band);
  if (!p) return 0;
  freq_t lo=p->_cal_frequency0,hi=p->_cal_frequency1;
  uint16_t n=p->_cal_sweep_points;
  TD.curve[band].range=tdr_range((hi-lo)/(n-1u),TD.vf);
  TD.curve[band].resolution=tdr_resolution(hi-lo,TD.vf);
  /* Render before borrowing spi_buffer. sweep(false) does not poll UI.
   * Restore ALL properties even when acquisition fails. */
  _Static_assert(sizeof spi_buffer>=sizeof current_props,"TDR SOL backup capacity");
  memcpy(spi_buffer,&current_props,sizeof current_props);
  memcpy(&current_props,p,sizeof current_props);
  set_sweep_points(n); set_sweep_frequency(ST_START,lo); set_sweep_frequency(ST_STOP,hi);
  bool ok=sweep(false);
  memcpy(&current_props,spi_buffer,sizeof current_props);
  return ok?n:0;
}
static void dt_tdr_peak(void) {
  unsigned b=TD.view,k=0;
  for(unsigned i=1;i<TDR_BINS;i++) if(TD.curve[b].db[i]>TD.curve[b].db[k]) k=i;
  TD.curve[b].mk=k; TD.msg=NULL; U.dirty=true;
}
static bool dt_tdr_one(unsigned band) {
  unsigned n=dt_tdr_acquire(band);
  if(!n || !tdr_transform(measured[0],n,TD.curve[band].db)) return false;
  dt_tdr_peak(); return true; /* capture sets TD.view=band */
}
static float dt_tdr_position(float off) {
  float f=(TD.curve[TD.view].mk+off)/(TDR_BINS-1);
  return TD.zn?TD.zlo+(TD.zhi-TD.zlo)*f:f;
}
/* Reacquire selected exact SOL grid once, then keep raw samples in the
 * existing inactive S21 workspace. No additional curve or RF buffer.
 * The background S11 sweeps use measured[0] only. */
static void dt_tdr_zoom(void) {
  unsigned b=TD.view;
  if(!TD.curve[b].valid) return;
  float center=dt_tdr_position(tdr_peak_offset(TD.curve[b].db,TD.curve[b].mk));
  float minspan=TD.curve[b].resolution/TD.curve[b].range;
  float span=TD.zn?fmaxf(minspan,(TD.zhi-TD.zlo)*.25f):fminf(1,4*minspan);
  unsigned n=TD.zn;
  if(!n) {
    TD.msg="Zoom sweep..."; dt_render();
    n=dt_tdr_acquire(b);
    TD.msg=NULL; U.have=false;
  }
  float lo=fmaxf(0,fminf(1-span,center-span*.5f));
  float hi=fminf(1,lo+span);
  /* Region validates its input before writing any output. The old curve
   * and window survive acquisition failure; no redundant full transform. */
  if(!n || !tdr_transform_region(measured[TD.zn?1:0],n,TD.curve[b].db,lo,hi)) {
    TD.msg="Zoom failed - retry"; U.dirty=true; return;
  }
  if(!TD.zn) {
    memcpy(measured[1],measured[0],n*sizeof measured[0][0]);
#if RF_CAP_TOOLBOX_S21
    T21.have=0;
#endif
    TD.zn=n;
  }
  TD.zlo=lo; TD.zhi=hi;
  dt_tdr_peak();
}

static void dt_tdr_full(void) {
  unsigned b=TD.view;
  float center=dt_tdr_position(tdr_peak_offset(TD.curve[b].db,TD.curve[b].mk));
  TD.curve[b].valid=tdr_transform(measured[1],TD.zn,TD.curve[b].db);
  TD.zn=0; TD.msg=NULL;
  TD.curve[b].mk=(uint8_t)(center*(TDR_BINS-1)+.5f);
  U.dirty=true;
}
static void dt_tdr_capture(void) {
  for(unsigned b=0;b<TDR_BANDS;b++) TD.curve[b].valid=0;
  TD.zn=0; TD.vf=dt_tdr_vf(); TD.view=TDR_HF;
  TD.msg=NULL;
  if(!dt_tdr_sol(TDR_HF)&&!dt_tdr_sol(TDR_VHF)&&!dt_tdr_sol(TDR_ULTRA)) { dt_go(V_TDR_SETUP,0); return; }
  dt_go(V_TDR_GRAPH,0);
  for(unsigned b=0;b<TDR_BANDS;b++) {
    if(!dt_tdr_sol(b)) continue;
    TD.msg=b==TDR_HF?"Sweeping HF...":b==TDR_VHF?"Sweeping VHF/UHF...":"Sweeping ULTRA...";
    /* Keep the completed curve hidden while acquiring the next. */
    TD.view=b; dt_render();
    TD.curve[b].valid=dt_tdr_one(b);
  }
  U.have=false;
  if(!TD.curve[0].valid&&!TD.curve[1].valid&&!TD.curve[2].valid) { TD.msg="No valid sweep - retry"; dt_go(V_TDR_SETUP,0); return; }
  TD.view=TD.curve[0].valid?TDR_HF:TD.curve[1].valid?TDR_VHF:TDR_ULTRA;
  if(TD.curve[0].valid&&TD.curve[1].valid &&
     tdr_detail_preferred(TD.curve[0].db,TD.curve[0].range,TD.curve[0].resolution,
                          TD.curve[1].db,TD.curve[1].range)) TD.view=TDR_VHF;
  TD.msg=NULL; U.dirty=true;
}
static unsigned dt_tdr_next(void) {
  for(unsigned j=1;j<TDR_BANDS;j++) {
    unsigned b=(TD.view+j)%TDR_BANDS;
    if(TD.curve[b].valid) return b;
  }
  return TD.view;
}
static void dt_tdr_toggle(void) { if(TD.zn) dt_tdr_zoom(); else { TD.msg=NULL; TD.view=dt_tdr_next(); U.dirty=true; } }
static void dt_tdr_move(int dir) {
  int k=(int)TD.curve[TD.view].mk+dir;
  if (TD.curve[TD.view].valid && k>=0 && k<TDR_BINS) { TD.curve[TD.view].mk=(uint8_t)k; U.dirty=true; }
}
static void dt_tdr_model(void) {
  unsigned b=TD.view;
  M.cal=TD.msg?dt_tdr_sol(b)!=NULL:TD.curve[b].valid;
  M.screen=DT_SCR_CHART; M.title=TD.zn?"TDR ZOOM":b==TDR_HF?"TDR OVERVIEW":b==TDR_VHF?"TDR DETAIL":"TDR ULTRA"; M.chart=DT_CHART_TDR;
  bool more=dt_tdr_next()!=b;
  M.note=TD.msg?TD.msg:TD.zn?(b==TDR_HF?"HF zoom | alias possible":b==TDR_VHF?"VHF zoom | alias possible":"ULTRA zoom | alias possible"):b==TDR_ULTRA?"Experimental | alias possible":(!more?"One band only | alias possible":"Hann | alias possible");
  M.cab_feet=!(DT_CFG_FLAGS & DT_FLAG_METRES);
  M.cab_vf=TD.vf; M.cab_len=TD.curve[b].range; M.x=TD.curve[b].resolution;
  if (TD.curve[b].valid) {
    M.chart_n=TDR_BINS; M.mk=TD.curve[b].mk;
    float off=tdr_peak_offset(TD.curve[b].db,M.mk);
    M.r=TD.curve[b].range*dt_tdr_position(off);
    M.flags=off!=0; M.cb[0]=TD.curve[b].db[M.mk];
    if(off) M.cb[0]-=.25f*(TD.curve[b].db[M.mk-1]-TD.curve[b].db[M.mk+1])*off;
    if(TD.zn) { M.swr=TD.zlo*TD.curve[b].range; M.cab_len=TD.zhi*TD.curve[b].range; M.flags|=2; }
    memcpy(M.ca,TD.curve[b].db,sizeof TD.curve[b].db);
  }
  if(TD.zn) { dt_set_keys("BACK","<",">","ZOOM"); M.keys[4]="PEAK"; }
  else { dt_set_keys("BACK","PEAK","ZOOM",more?"VIEW":"SCAN"); if(more) M.keys[4]="SCAN"; }
}
