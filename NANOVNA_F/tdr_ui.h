/* TDR Auto: up to three calibrated snapshots, no writes to SOL slots. */
#include "tdr_math.h"
enum { TDR_HF, TDR_VHF, TDR_ULTRA, TDR_BANDS };
static struct {
  struct { float db[TDR_BINS], range, resolution; uint8_t valid, mk; } curve[TDR_BANDS];
  float vf;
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
      (p->_cal_frequency1-p->_cal_frequency0)%(p->_cal_sweep_points-1u)) return NULL;
  return p;
}
static void dt_tdr_open(void) {
  for(unsigned b=0;b<TDR_BANDS;b++) TD.curve[b].valid=0;
  TD.msg=NULL; dt_go(V_TDR_SETUP,0);
}
static bool dt_tdr_one(unsigned band) {
  const properties_t *p=dt_tdr_sol(band);
  if (!p) return false;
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
  if (ok) ok=tdr_transform(measured[0],n,TD.curve[band].db);
  if (ok) {
    TD.curve[band].mk=0;
    for(unsigned k=1;k<TDR_BINS;k++)
      if(TD.curve[band].db[k]>TD.curve[band].db[TD.curve[band].mk]) TD.curve[band].mk=k;
  }
  return ok;
}
static void dt_tdr_capture(void) {
  for(unsigned b=0;b<TDR_BANDS;b++) TD.curve[b].valid=0;
  TD.vf=dt_tdr_vf(); TD.view=TDR_HF;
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
static void dt_tdr_toggle(void) { TD.view=dt_tdr_next(); U.dirty=true; }
static void dt_tdr_move(int dir) {
  int k=(int)TD.curve[TD.view].mk+dir;
  if (TD.curve[TD.view].valid && k>=0 && k<TDR_BINS) { TD.curve[TD.view].mk=(uint8_t)k; U.dirty=true; }
}
static void dt_tdr_model(void) {
  unsigned b=TD.view;
  M.cal=TD.msg?dt_tdr_sol(b)!=NULL:TD.curve[b].valid;
  M.screen=DT_SCR_CHART; M.title=b==TDR_HF?"TDR OVERVIEW":b==TDR_VHF?"TDR DETAIL":"TDR ULTRA"; M.chart=DT_CHART_TDR;
  bool more=dt_tdr_next()!=b;
  M.note=TD.msg?TD.msg:b==TDR_ULTRA?"Experimental | alias possible":(!more?"One band only | alias possible":"Hann | alias possible");
  M.cab_vf=TD.vf; M.cab_len=TD.curve[b].range; M.x=TD.curve[b].resolution;
  if (TD.curve[b].valid) {
    M.chart_n=TDR_BINS; M.mk=TD.curve[b].mk; M.r=TD.curve[b].range*M.mk/(TDR_BINS-1);
    memcpy(M.ca,TD.curve[b].db,sizeof TD.curve[b].db);
  }
  dt_set_keys("BACK","<",">",more?"VIEW":"SCAN");
  if(more) M.keys[4]="SCAN";
}
