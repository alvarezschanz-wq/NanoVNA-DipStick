/* RF adapter for exclusive PC Link, included after dt_ui.c. GPL-3.0-or-later.
 * Never changes local sweep settings, saved calibration state, or Flash. */
static const s21_meta_t *pc_s21_meta;
static const properties_t *pc_s21_props;
static bool pc_s11_exact;
static bool pc_s11_ready(uint32_t lo,uint32_t hi){
  return (cal_status&(CALSTAT_APPLY|CALSTAT_ED|CALSTAT_ES|CALSTAT_ER))==(CALSTAT_APPLY|CALSTAT_ED|CALSTAT_ES|CALSTAT_ER)
    && current_props._reserved!=DT_CAL_STARTER && cal_sweep_points>=2 && cal_sweep_points<=SWEEP_POINTS_MAX
    && cal_frequency0<=lo && cal_frequency1>=hi && cal_frequency1>cal_frequency0;
}
static void pc_rf_reset(void){
  pc_s21_meta=NULL;pc_s21_props=NULL;pc_s11_exact=false;
}
/* Remote samples share the local arrays; no result or unfinished ISO
 * standard can remain valid after the handoff. Preserve slot and grid. */
static void pc_rf_end_session(void){
  pc_rf_reset();
  memset(measured,0,sizeof measured);
  T21.have=T21.step=T21.busy=T21.calibrated=0;
  T21.msg=NULL;
}
bool pc_rf_prepare(uint32_t lo,uint32_t hi,unsigned n,bool corrected){
  pc_rf_reset();
  if(!corrected)return true;
  if(!pc_s11_ready(lo,hi))return false;
  pc_s11_exact=cal_frequency0==lo && cal_frequency1==hi && cal_sweep_points==n;
  const s21_meta_t *m=s21_get(T21.slot);
  if(!m||m->lo>lo||m->hi<hi)return false;
  const properties_t *p=(const properties_t *)SLOT_ADDR(T21.slot);
  /* Check the complete S21 grid before any acquisition, including harmonic boundaries. */
  for(unsigned i=0;i<n;i++){
    uint32_t f=lo+(uint32_t)((uint64_t)(hi-lo)*i/(n-1));float iso[2],tr[2];
    if(!s21_interp(p->_cal_data[S21_ISO],m->points,m->lo,m->hi,f,iso)||
       !s21_interp(p->_cal_data[S21_TRACK],m->points,m->lo,m->hi,f,tr)||s21_power(tr)<1e-20f)return false;
  }
  pc_s21_meta=m;pc_s21_props=p;return true;
}
bool pc_rf_sample(unsigned channel,unsigned i,uint32_t f,bool corrected){
  if(channel>1||i>=SWEEP_POINTS_MAX)return false;
  cf_t g;rf_set_freq(f);
  if(!(channel?rf_measure_s21(&g,NSAMP_SWEEP):rf_measure_s11(&g,NSAMP_SWEEP)))return false;
  float d[2]={g.re,g.im};
  if(corrected){
    if(channel){float iso[2],tr[2],raw[2]={d[0],d[1]};const s21_meta_t *m=pc_s21_meta;const properties_t *p=pc_s21_props;
      if(!m||!p||!s21_interp(p->_cal_data[S21_ISO],m->points,m->lo,m->hi,f,iso)||
        !s21_interp(p->_cal_data[S21_TRACK],m->points,m->lo,m->hi,f,tr)||!s21_correct(raw,iso,tr,d))return false;
    }else{float c[3][2];
      if(pc_s11_exact){for(unsigned k=0;k<3;k++)memcpy(c[k],cal_data[k][i],sizeof c[k]);}
      else cal_interpolate(f,c);
      float mr=d[0]-c[ETERM_ED][0],mi=d[1]-c[ETERM_ED][1];
      float er=c[ETERM_ER][0]+mr*c[ETERM_ES][0]-mi*c[ETERM_ES][1];
      float ei=c[ETERM_ER][1]+mr*c[ETERM_ES][1]+mi*c[ETERM_ES][0];
      float sq=er*er+ei*ei;if(!isfinite(sq)||sq<1e-20f)return false;apply_error_term(d,c);
    }
  }
  if(!isfinite(d[0])||!isfinite(d[1]))return false;
  measured[channel][i][0]=d[0];measured[channel][i][1]=d[1];return true;
}
const float *pc_rf_value(unsigned channel,unsigned i){return measured[channel][i];}
