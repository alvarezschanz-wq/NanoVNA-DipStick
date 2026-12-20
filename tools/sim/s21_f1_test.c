/* Host tests of the actual F1 transmission math, storage and UI workspace.
 * Linux: mmap models the existing 44 KB internal flash area (no device access).
 * GPL-3.0-or-later. */
#include <assert.h>
#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <string.h>
#include <math.h>
#include <sys/mman.h>
#include "dt_screens.h"
#include "rf.h"
#include "../../NANOVNA_F/usb_cdc.h"
#define SWEEP_POINTS_MAX 201
#define SWEEP_POINTS_MIN 21
#define SAVEAREA_MAX 5
#define FREQUENCY_MIN 50000u
#ifdef DT_FV3_TOOLBOX
#define FREQUENCY_MAX 3000000000u
static int lmx=1;
int rf_v3_lmx(void) { return lmx; }
#elif defined(DT_FV2D_TOOLBOX)
#define FREQUENCY_MAX 3000000000u
static bool fv2d_mirror;
#else
#define FREQUENCY_MAX 1300000000u
#endif
#define FV2_MAGIC 0x44543246u
#ifdef DT_FV2D_TOOLBOX
#define BASE 0x08080000u
#else
#define BASE 0x0803c000u
#endif
#define SLOT_ADDR(i) (BASE+0x1000u+(uint32_t)(i)*0x2000u)
#define NSAMP_SWEEP 96u
#define NSAMP_CAL 384u
#define VNA_PI 3.14159265358979323846f
typedef uint32_t freq_t;
typedef struct {
  uint32_t magic;
  freq_t _cal_frequency0,_cal_frequency1,_frequency0,_frequency1;
  uint16_t _cal_status,_sweep_points,_cal_sweep_points;
  uint8_t _reserved,_spare;
  float _cal_data[5][SWEEP_POINTS_MAX][2];
  uint32_t checksum;
} properties_t;
static properties_t current_props;
static uint16_t spi_buffer[480*16] __attribute__((aligned(4)));
static float measured[2][SWEEP_POINTS_MAX][2];
static uint32_t checksum(const void *p,uint32_t len) {
  const uint32_t *w=p; uint32_t v=0;
  for(unsigned i=0;i<len/4;i++) v=((v<<5)|(v>>27))+w[i];
  return v;
}
static const properties_t *get_properties(int id) {
  if(id<0 || id>=SAVEAREA_MAX) return NULL;
  const properties_t *p=(const void *)(uintptr_t)SLOT_ADDR(id);
  return p->magic==FV2_MAGIC && p->checksum==checksum(p,offsetof(properties_t,checksum))?p:NULL;
}
static int fail_write,erase_count;
static int flash2_erase(uint32_t a,uint32_t n) {
  assert(a>=BASE+0x1000 && a+n<=BASE+0xb000 && a%0x800==0 && n%0x800==0);
  memset((void *)(uintptr_t)a,0xff,n); erase_count++; return 1;
}
static int flash2_write(uint32_t a,const void *src,uint32_t n) {
  assert(a>=BASE+0x1000 && a+n<=BASE+0xb000);
  if(fail_write) return 0;
  uint8_t *dst=(void *)(uintptr_t)a; const uint8_t *s=src;
  for(unsigned i=0;i<n;i++) { assert((dst[i]&s[i])==s[i]); dst[i]=s[i]; }
  return 1;
}
#include "../../NANOVNA_F/s21_store.h"
enum { V_S21_SETUP,V_S21_CAL,V_S21_CHART,V_KEYPAD,V_HELP,V_ADV,V_MENU,V_CHECK,V_CHART,V_TUNE };
static struct { int view,sel,dirty,kp_target,help_from; char kp[11]; const char *kp_err; } U;
static dt_model_t M;
static void dt_go(int v,int s) { U.view=v; U.sel=s; U.dirty=1; }
static void dt_set_keys(const char *a,const char *b,const char *c,const char *d) { M.keys[0]=a; M.keys[1]=b; M.keys[2]=c; M.keys[3]=d; }
static unsigned operation_requested,abort_at,scans;
static void input_poll(void) { if(abort_at && ++scans>=abort_at) operation_requested=1; }
static uint32_t freq; static int rf_mode;
static unsigned invalid_at, rf_calls;
void rf_set_freq(uint32_t f) { freq=f; }
int rf_measure_s21(cf_t *g,uint32_t n) {
  (void)n;
  assert(freq>=FREQUENCY_MIN && freq<=FREQUENCY_MAX);
  if(rf_mode==3) return 0;
  if(invalid_at && ++rf_calls==invalid_at) { *g=(cf_t){NAN,0}; return 1; }
  /* isolation .01+j.02; tracking .5+j.25; DUT .5-j.25 */
  *g=rf_mode==0?(cf_t){.01f,.02f}:rf_mode==1?(cf_t){.51f,.27f}:(cf_t){.3225f,.02f};
  return 1;
}
#include "../../NANOVNA_F/s21_ui.h"
/* Test fixture: same S11 maths as dipstick.c, with simulated acquisition. */
#define CALSTAT_APPLY 0x100
#define CALSTAT_ED 0x001
#define CALSTAT_ES 0x020
#define CALSTAT_ER 0x040
#define ETERM_ED 0
#define ETERM_ES 1
#define ETERM_ER 2
#define DT_CAL_STARTER 0xD3
#define cal_status current_props._cal_status
#define cal_frequency0 current_props._cal_frequency0
#define cal_frequency1 current_props._cal_frequency1
#define cal_sweep_points current_props._cal_sweep_points
#define cal_data current_props._cal_data
int rf_measure_s11(cf_t *g,uint32_t n){(void)n;if(rf_mode==3)return 0;*g=(cf_t){.2f,-.1f};return 1;}
static void apply_error_term(float d[2], float c[3][2]) {
  float mr = d[0] - c[ETERM_ED][0], mi = d[1] - c[ETERM_ED][1];
  float er = c[ETERM_ER][0] + mr * c[ETERM_ES][0] - mi * c[ETERM_ES][1];
  float ei = c[ETERM_ER][1] + mr * c[ETERM_ES][1] + mi * c[ETERM_ES][0];
  float sq = er * er + ei * ei;
  if (sq <= 0) return;
  d[0] = (mr * er + mi * ei) / sq;
  d[1] = (mi * er - mr * ei) / sq;
}
// Error terms at f, from the stored calibration's own frequency grid
static void cal_interpolate(freq_t f, float c[3][2]) {
  int n = cal_sweep_points, i = 0;
  float t = 0;
  if (n < 2 || f <= cal_frequency0) i = 0;
  else if (f >= cal_frequency1) { i = n - 2; t = 1; }
  else {
    uint32_t span = cal_frequency1 - cal_frequency0;
    uint64_t pos = (uint64_t)(f - cal_frequency0) * (uint32_t)(n - 1);
    i = (int)(pos / span);
    t = (float)(uint32_t)(pos % span) / (float)span;
    if (i > n - 2) { i = n - 2; t = 1; }
  }
  for (int k = 0; k < 3; k++)
    for (int j = 0; j < 2; j++) {
      float a = cal_data[k][i][j], b = n > 1 ? cal_data[k][i + 1][j] : a;
      c[k][j] = a + (b - a) * t;
    }
}

#ifndef DT_FV3_TOOLBOX
#include "../../NANOVNA_F/pc_rf.h"
#endif

static uint32_t gfx_mem[(8020+(sizeof(void*)-4)*2*150)/4];
static uint8_t fb[DT_DH][DT_DW][3];
static void flush(int y,int h,const uint16_t *buf) {
  for(int j=0;j<h;j++) for(int x=0;x<DT_DW;x++) {
    uint16_t v=buf[j*DT_DW+x]; v=(uint16_t)((v>>8)|(v<<8));
    fb[y+j][x][0]=((v>>11)&31)*255/31; fb[y+j][x][1]=((v>>5)&63)*255/63; fb[y+j][x][2]=(v&31)*255/31;
  }
}
static unsigned test_theme;
static void dt_render(void) {
  memset(&M,0,sizeof M); M.theme=test_theme; M.battery=87; M.sel=U.sel;
  dt_gfx_set_memory(gfx_mem,sizeof gfx_mem); dt_s21_model(); dt_screen_build(&M);
  assert(!dt_gfx_overflow());
  /* Real renderer and flash writer share this buffer; poison it as well so
     isolation / previous live data cannot accidentally depend on scratch. */
  memset(spi_buffer,0xa5,sizeof spi_buffer);
  dt_gfx_render(0,DT_H,spi_buffer,sizeof spi_buffer/sizeof spi_buffer[0],flush);
}
static void screenshot(const char *name) {
  dt_render(); FILE *f=fopen(name,"wb"); assert(f); fprintf(f,"P6\n%d %d\n255\n",DT_DW,DT_DH); fwrite(fb,1,sizeof fb,f); fclose(f);
}
static void old_s11(int slot) {
  memset(&current_props,0,sizeof current_props);
  current_props.magic=FV2_MAGIC; current_props._cal_status=0x161;
  current_props._cal_frequency0=1500000; current_props._cal_frequency1=31000000;
  current_props._frequency0=14000000; current_props._frequency1=14350000;
  current_props._sweep_points=101; current_props._cal_sweep_points=201;
  for(unsigned i=0;i<201;i++) for(unsigned k=0;k<3;k++) {
    current_props._cal_data[k][i][0]=(float)(i+k)/101; current_props._cal_data[k][i][1]=-(float)i/301;
  }
  current_props.checksum=checksum(&current_props,offsetof(properties_t,checksum));
  assert(flash2_erase(SLOT_ADDR(slot),0x2000)); assert(flash2_write(SLOT_ADDR(slot),&current_props,sizeof current_props));
}
int main(void) {
  assert(mmap((void *)(uintptr_t)BASE,0xb000,PROT_READ|PROT_WRITE,MAP_PRIVATE|MAP_ANONYMOUS|MAP_FIXED_NOREPLACE,-1,0)==(void *)(uintptr_t)BASE);
  memset((void *)(uintptr_t)BASE,0xff,0xb000);
  memset((void *)(uintptr_t)BASE,0xa5,0x1000); /* sentinel config + results */
  float raw[2]={.3225f,.02f}, iso[2]={.01f,.02f}, tr[2]={.5f,.25f}, out[2];
  assert(s21_correct(raw,iso,tr,out)); assert(fabsf(out[0]-.5f)<1e-6 && fabsf(out[1]+.25f)<1e-6);
  assert(!s21_correct(raw,iso,(float[2]){0,0},out));
  float v[3][2]={{0,0},{1,2},{2,4}};
  assert(s21_interp(v,3,50000,50005,50002,out) && out[0]==1);
  assert(s21_interp(v,3,50000,50006,50005,out) && fabsf(out[0]-1.6666667f)<1e-6);
  assert(s21_interp(v,3,50000,50006,50006,out) && out[0]==2);
  assert(!s21_interp(v,3,50000,50006,49999,out));
  assert(!s21_interp(v,3,269000000,273000000,270000000,out));
  puts("PASS complex correction, singular tracking, integer grid and harmonic boundary");
  old_s11(0); properties_t baseline=current_props;
  memset(measured[0],0x57,sizeof measured[0]);
  unsigned char s11_sentinel[sizeof measured[0]];
  memcpy(s11_sentinel,measured[0],sizeof s11_sentinel);
  /* Actual idle-view predicate used by the F1 main loop. */
  for (int cycle=0;cycle<30;cycle++) {
    dt_go(V_S21_SETUP,0); assert(dt_s21_idle_view());
    dt_go(V_S21_CAL,0); assert(dt_s21_idle_view());
    dt_go(V_KEYPAD,0); U.kp_target=2; assert(dt_s21_idle_view());
    U.kp_target=3; assert(dt_s21_idle_view());
    U.kp_target=0; assert(!dt_s21_idle_view());
    U.kp_target=1; assert(!dt_s21_idle_view());
    dt_go(V_HELP,0); U.help_from=V_S21_SETUP; assert(dt_s21_idle_view());
    U.help_from=V_S21_CHART; assert(dt_s21_idle_view());
    U.help_from=V_CHART; assert(!dt_s21_idle_view());
    dt_go(V_S21_CHART,0); assert(!dt_s21_idle_view());
    dt_go(V_ADV,0); assert(!dt_s21_idle_view());
    dt_go(V_MENU,0); assert(!dt_s21_idle_view());
    dt_go(V_CHECK,0); assert(!dt_s21_idle_view());
    dt_go(V_CHART,0); assert(!dt_s21_idle_view());
    dt_go(V_TUNE,0); assert(!dt_s21_idle_view());
  }
  puts("PASS S21 idle view predicate, 30 cycles, S11 views unaffected");
  dt_s21_open(); screenshot("s21_setup.ppm");
  T21.lo=1000000; T21.hi=30000000; T21.n=201; T21.mk=100;
  dt_s21_cal_begin(); screenshot("s21_isolation.ppm");
  rf_mode=0; dt_s21_cal_measure(); assert(T21.step==1 && !s21_get(0)); screenshot("s21_thru.ppm");
  rf_mode=0; dt_s21_cal_measure(); assert(T21.step==1 && !s21_get(0));
  rf_mode=3; dt_s21_cal_measure(); assert(T21.step==1 && !s21_get(0));
  rf_mode=1; dt_s21_cal_measure(); assert(T21.step==2 && s21_get(0));
  assert(!memcmp(get_properties(0),&baseline,offsetof(properties_t,_cal_data)+3*sizeof baseline._cal_data[0]));
  assert(!memcmp(&current_props,&baseline,sizeof baseline));
  puts("PASS old S11 preserved byte-for-byte in header and first three tables; no write before valid THRU");
  dt_go(V_S21_CHART,0); rf_mode=2; assert(dt_s21_sweep(false)); assert(T21.have && T21.calibrated);
#ifdef DT_FV3_TOOLBOX
  assert(fabsf(S21_LIVE[100][0]-.5f)<1e-6 && fabsf(S21_LIVE[100][1]-.25f)<1e-6);
  T21.n=101; assert(!dt_s21_cover()); T21.n=201; assert(dt_s21_cover());
  lmx=0; assert(!dt_s21_scan(S21_SCAN,NSAMP_SWEEP,false,NULL));
  lmx=1;
#else
  assert(fabsf(S21_LIVE[100][0]-.5f)<1e-6 && fabsf(S21_LIVE[100][1]+.25f)<1e-6);
#endif
#ifdef DT_FV2D_TOOLBOX
  T21.n=101; assert(!dt_s21_cover()); T21.n=201; assert(dt_s21_cover());
  T21.hi++; assert(!dt_s21_scan(S21_SCAN,NSAMP_SWEEP,false,NULL)); T21.hi--;
  fv2d_mirror=true; assert(dt_s21_sweep(false)); assert(fabsf(S21_LIVE[100][1]-.25f)<1e-6);
  fv2d_mirror=false; assert(dt_s21_sweep(false));
#endif
  screenshot("s21_logmag.ppm"); T21.phase=1; screenshot("s21_phase.ppm");
  float before=S21_LIVE[0][0]; abort_at=2; scans=0; operation_requested=0; rf_mode=1;
  assert(!dt_s21_sweep(true)); assert(T21.have && S21_LIVE[0][0]==before);
  operation_requested=abort_at=0; rf_mode=3; assert(!dt_s21_sweep(true) && !T21.have);
  puts("PASS calibrated live sweep, marker, interrupted sweep and receiver failure");
  /* Saving S11 must preserve S21 independently, even with a different grid. */
  current_props._cal_frequency0=7000000; current_props._cal_frequency1=7300000;
  current_props._cal_data[0][0][0]=.123f;
  assert(!s21_preserve_on_s11_save(0,s21_get(0))); assert(get_properties(0)->_cal_frequency0==7000000);
  assert(s21_get(0)->lo==1000000 && s21_get(0)->points==201);
  /* S21 alone in a virgin slot must not appear as a valid S11 slot. */
  T21.slot=4; dt_s21_cal_begin(); rf_mode=0; dt_s21_cal_measure(); rf_mode=1; dt_s21_cal_measure();
  assert(s21_get(4) && !get_properties(4));
  assert(!s21_preserve_on_s11_save(4,s21_get(4))); assert(s21_get(4) && get_properties(4));
  uint8_t *p=(void *)(uintptr_t)(SLOT_ADDR(4)+sizeof(properties_t)); p[4]^=1; assert(!s21_get(4) && get_properties(4));
  assert(!s21_get(-1) && !s21_get(5));
  assert(!s21_get(1));
  T21.slot=1; T21.have=0; rf_mode=2; assert(dt_s21_sweep(false) && !T21.calibrated);
  T21.phase=0; dt_go(V_S21_CHART,0); screenshot("s21_raw.ppm");
  float saved[SWEEP_POINTS_MAX][2]; memcpy(saved,S21_LIVE,sizeof saved);
  int writes_before=erase_count;
  invalid_at=4; rf_calls=0; rf_mode=1;
  assert(!dt_s21_sweep(false) && !T21.have && T21.msg);
  assert(rf_calls==4 && !memcmp(saved,S21_LIVE,sizeof saved) && erase_count==writes_before);
  invalid_at=0; rf_mode=2; assert(dt_s21_sweep(false) && T21.have);
  /* A receiver may report success with a nonfinite sample: prevent ISO save/progression. */
  dt_s21_cal_begin(); invalid_at=4; rf_calls=0; rf_mode=0;
  dt_s21_cal_measure(); assert(T21.step==0 && !s21_get(1) && erase_count==writes_before);
  invalid_at=0; rf_mode=2;
  puts("PASS partial nonfinite RAW sweep and ISO rejected; no publication or Flash erase");

  for(unsigned i=0;i<0x1000;i++) assert(((uint8_t *)(uintptr_t)BASE)[i]==0xa5);
  puts("PASS independent slots, S11 re-save, S21-only, corrupt trailer, raw mode, flash bounds");
  /* Worst-case phase-wrap drawing; all points within arena capacity. */
  T21.n=201; T21.have=1; T21.phase=1; T21.mk=200;
  for(unsigned i=0;i<201;i++){ float a=(i%4<2?170:-170)*VNA_PI/180; S21_LIVE[i][0]=cosf(a); S21_LIVE[i][1]=sinf(a); }
  dt_render(); puts("PASS 201-point worst-case phase rendering");
  /* Short-grid calibration after a full grid: zero all unused row entries,
     preserve the reference through display refresh and THRU failures. */
  T21.n=21; T21.mk=10; T21.slot=2; dt_s21_cal_begin(); assert(!T21.have);
  rf_mode=0; dt_s21_cal_measure(); assert(T21.step==1);
  dt_render(); rf_mode=3; dt_s21_cal_measure(); assert(T21.step==1);
  dt_render(); rf_mode=1; dt_s21_cal_measure(); assert(T21.step==2 && s21_get(2));
  const properties_t *shortcal=(const void *)(uintptr_t)SLOT_ADDR(2);
  for(unsigned i=21;i<201;i++) for(unsigned j=0;j<2;j++) {
    assert(shortcal->_cal_data[S21_TRACK][i][j]==0);
    assert(shortcal->_cal_data[S21_ISO][i][j]==0);
  }
  dt_go(V_S21_CHART,0); rf_mode=2; assert(dt_s21_sweep(false));
  dt_render(); assert(fabsf(S21_LIVE[10][0]-.5f)<1e-6);
  assert(!memcmp(measured[0],s11_sentinel,sizeof s11_sentinel));
  puts("PASS shared drawing / flash scratch, short-grid calibration, S11 measurement buffer untouched");
#ifndef DT_FV3_TOOLBOX
  for(unsigned theme=0;theme<5;theme++) {
    memset(&M,0,sizeof M); M.theme=theme; M.screen=DT_SCR_HELP; M.title="PC LINK"; M.cal=-1; M.battery=87; M.note=F1_USB_NOTE;
    dt_gfx_set_memory(gfx_mem,sizeof gfx_mem); dt_screen_build(&M);
    extern uint8_t dt_help_clipped; assert(!dt_help_clipped && !dt_gfx_overflow());
    dt_gfx_render(0,DT_H,spi_buffer,sizeof spi_buffer/sizeof spi_buffer[0],flush);
    if(theme==0){FILE *f=fopen("pc_link.ppm","wb");assert(f);fprintf(f,"P6\n%d %d\n255\n",DT_DW,DT_DH);fwrite(fb,1,sizeof fb,f);fclose(f);}
  }
  puts("PASS PC Link model renders within original graphics arena in all five themes");
  /* Remote reads must not write Flash or modify current_props/T21. */
  T21.slot=0;current_props._cal_frequency0=1000000;current_props._cal_frequency1=30000000;
  current_props._cal_sweep_points=201;current_props._cal_status=0x161;
  for(unsigned i=0;i<201;i++){
    current_props._cal_data[0][i][0]=.1f;current_props._cal_data[0][i][1]=0;
    current_props._cal_data[1][i][0]=current_props._cal_data[1][i][1]=0;
    current_props._cal_data[2][i][0]=.5f;current_props._cal_data[2][i][1]=0;
  }
  properties_t local=current_props;int writes=erase_count;
  assert(pc_rf_prepare(1000000,30000000,201,true));rf_mode=2;
  assert(pc_rf_sample(0,100,15500000,true));assert(fabsf(pc_rf_value(0,100)[0]-.2f)<1e-6);
  assert(fabsf(pc_rf_value(0,100)[1]+.2f)<1e-6);
  assert(pc_rf_sample(1,100,15500000,true));assert(fabsf(pc_rf_value(1,100)[0]-.5f)<1e-6);
  assert(fabsf(pc_rf_value(1,100)[1]+.25f)<1e-6);
#ifdef DT_FV2D_TOOLBOX
  fv2d_mirror=true;
  assert(pc_rf_sample(0,100,15500000,true));assert(fabsf(pc_rf_value(0,100)[1]-.2f)<1e-6);
  assert(pc_rf_sample(1,100,15500000,true));assert(fabsf(pc_rf_value(1,100)[1]-.25f)<1e-6);
  assert(!pc_rf_prepare(1000000,30000000,101,true));
  fv2d_mirror=false;
#endif
  assert(!pc_rf_prepare(50000,30000000,101,true));
  assert(pc_rf_prepare(50000,30000000,101,false));assert(pc_rf_sample(1,0,50000,false));
  assert(fabsf(pc_rf_value(1,0)[0]-.3225f)<1e-6);
  assert(erase_count==writes&&!memcmp(&local,&current_props,sizeof local));
  puts("PASS remote RF adapter, known S11/S21 correction, raw mode, out-of-range rejection and no Flash writes");

#endif
#if RF_CAP_FILTER_UI
  /* Integrated S21 model + calibration/RF adapter + physical renderer. */
  T21.lo=4431000;T21.hi=4433000;T21.n=201;T21.mk=100;T21.filter_type=FC_AUTO;
  dt_go(V_S21_SETUP,8);dt_render();assert(M.n_items==9 && !strcmp(M.items[8].value,"AUTO"));
  screenshot("filter_setup.ppm");
  for(unsigned t=1;t<=FC_TYPE_COUNT;t++) {dt_s21_setup_select();assert(T21.filter_type==t%FC_TYPE_COUNT);}
  /* Wrong span should not enter the analyzer. */
  T21.hi=T21.lo+199;U.sel=7;dt_s21_setup_select();assert(U.view==V_S21_SETUP&&T21.msg);
  T21.hi=4433000;dt_s21_setup_select();assert(T21.filter==1&&U.view==V_S21_CHART&&!T21.have);
  T21.have=1;T21.calibrated=1;T21.mk=100;
  unsigned flash_writes=erase_count;
  uint32_t before_props=checksum(&current_props,sizeof current_props);
  static float live[201][2];
  for(unsigned type=FC_LPF;type<=FC_BRF;type++){
    for(unsigned i=0;i<201;i++){
      float x=(float)i;
      float db=type==FC_LPF?-2-fmaxf(0,x-50)*.5f:type==FC_HPF?-2-fmaxf(0,150-x)*.5f:
        type==FC_BRF?-2-fmaxf(0,80-fabsf(x-100)):-10-.75f*fabsf(x-100);
      S21_LIVE[i][0]=powf(10,db/20);S21_LIVE[i][1]=0;
    }
    memcpy(live,S21_LIVE,sizeof live);
    for(test_theme=0;test_theme<5;test_theme++) {
      T21.filter=1;dt_render();assert(M.chart==DT_CHART_FILTER&&M.flags&&M.band_hi>M.band_lo&&!strcmp(M.title,fc_title(type)));
      assert(dt_key_at(&M,DT_W*5/8)==3);
      if(test_theme==0){char f[32];snprintf(f,sizeof f,"filter_%s_graph.ppm",fc_mode_name(type));screenshot(f);}
      for(unsigned page=2;page<=4;page++){
        dt_s21_toggle();dt_render();assert(T21.filter==page&&M.screen==DT_SCR_LIST&&M.chart_n==0);
        assert(dt_key_at(&M,DT_W/4)==1&&dt_key_at(&M,3*DT_W/4)==0);
        if(page==2)assert(strcmp(M.items[1].value,"N/A"));
        if(test_theme==0){char f[40];snprintf(f,sizeof f,"filter_%s_page%u.ppm",fc_mode_name(type),page);screenshot(f);}
      }
      dt_s21_toggle();assert(T21.filter==1);assert(!memcmp(live,S21_LIVE,sizeof live));
    }
  }
  test_theme=0;T21.filter=2;T21.filter_type=FC_BPF;T21.calibrated=0;dt_render();assert(!strcmp(M.items[3].value,"N/A"));
  T21.have=0;dt_render();assert(!strcmp(M.items[0].value,"N/A"));
  T21.have=1;S21_LIVE[0][0]=NAN;dt_render();assert(!strcmp(M.items[0].value,"N/A"));
  T21.filter=1;dt_render();assert(M.chart_n==0&&!M.flags);
  dt_go(V_S21_SETUP,6);dt_s21_setup_select();assert(T21.filter==0&&!T21.have);dt_s21_toggle();assert(T21.phase==1);
  assert(erase_count==flash_writes&&checksum(&current_props,sizeof current_props)==before_props);
  puts("PASS integrated universal filter: setup cycle, all modes and pages, 5 themes, RAW, invalid data, return to S21, no Flash writes or live buffer changes");
#endif
  puts("ALL S21 TESTS PASSED");
}
