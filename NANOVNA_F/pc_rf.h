/* RF adapter for exclusive PC Link, included after dt_ui.c. GPL-3.0-or-later.
 * Never changes local sweep settings, calibration state, or Flash. */
static const s21_meta_t *pc_s21_meta;
static const properties_t *pc_s21_props;
static bool pc_s11_exact;
static bool pc_s11_ready(uint32_t lo,uint32_t hi){
  return (cal_status&(CALSTAT_APPLY|CALSTAT_ED|CALSTAT_ES|CALSTAT_ER))==(CALSTAT_APPLY|CALSTAT_ED|CALSTAT_ES|CALSTAT_ER)
    && current_props._reserved!=DT_CAL_STARTER && cal_sweep_points>=2 && cal_sweep_points<=SWEEP_POINTS_MAX
    && cal_frequency0<=lo && cal_frequency1>=hi && cal_frequency1>cal_frequency0;
}
bool pc_rf_prepare(uint32_t lo,uint32_t hi,unsigned n,bool corrected){
  pc_s21_meta=NULL;pc_s21_props=NULL;pc_s11_exact=false;
  if(!corrected)return true;
  if(!pc_s11_ready(lo,hi))return false;
#ifdef DT_FV2D_TOOLBOX
  if(!rf_grid_valid(cal_frequency0,cal_frequency1,cal_sweep_points,RF_FV2_MIN_HZ,RF_FV2_MAX_HZ,2,SWEEP_POINTS_MAX))return false;
#endif
  pc_s11_exact=cal_frequency0==lo && cal_frequency1==hi && cal_sweep_points==n;
  const s21_meta_t *m=s21_get(T21.slot);
#ifdef DT_FV2D_TOOLBOX
  if(!m || m->lo!=lo || m->hi!=hi || m->points!=n || !rf_uniform_step(lo,hi,n))return false;
#else
  if(!m||m->lo>lo||m->hi<hi)return false;
#endif
  const properties_t *p=(const properties_t *)SLOT_ADDR(T21.slot);
  /* Check the complete S21 grid before any acquisition, including harmonic boundaries. */
  for(unsigned i=0;i<n;i++){
    uint32_t f=rf_grid_hz(lo,hi,n,i);float iso[2],tr[2];
#ifdef DT_FV2D_TOOLBOX
    memcpy(iso,p->_cal_data[S21_ISO][i],sizeof iso);
    memcpy(tr,p->_cal_data[S21_TRACK][i],sizeof tr);
    if(!rf_complex_valid(iso[0],iso[1]) || !rf_complex_valid(tr[0],tr[1]) || s21_power(tr)<1e-20f)return false;
#else
    if(!s21_interp(p->_cal_data[S21_ISO],m->points,m->lo,m->hi,f,iso)||
       !s21_interp(p->_cal_data[S21_TRACK],m->points,m->lo,m->hi,f,tr)||s21_power(tr)<1e-20f)return false;
#endif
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
#ifdef DT_FV2D_TOOLBOX
      if(!m||!p||i>=m->points||rf_grid_hz(m->lo,m->hi,m->points,i)!=f)return false;
      memcpy(iso,p->_cal_data[S21_ISO][i],sizeof iso);
      memcpy(tr,p->_cal_data[S21_TRACK][i],sizeof tr);
      if(!s21_correct(raw,iso,tr,d))return false;
#else
      if(!m||!p||!s21_interp(p->_cal_data[S21_ISO],m->points,m->lo,m->hi,f,iso)||
        !s21_interp(p->_cal_data[S21_TRACK],m->points,m->lo,m->hi,f,tr)||!s21_correct(raw,iso,tr,d))return false;
#endif
    }else{float c[3][2];
      if(pc_s11_exact){for(unsigned k=0;k<3;k++)memcpy(c[k],cal_data[k][i],sizeof c[k]);}
      else cal_interpolate(f,c);
      float mr=d[0]-c[ETERM_ED][0],mi=d[1]-c[ETERM_ED][1];
      float er=c[ETERM_ER][0]+mr*c[ETERM_ES][0]-mi*c[ETERM_ES][1];
      float ei=c[ETERM_ER][1]+mr*c[ETERM_ES][1]+mi*c[ETERM_ES][0];
      float sq=er*er+ei*ei;if(!isfinite(sq)||sq<1e-20f)return false;apply_error_term(d,c);
    }
  }
#ifdef DT_FV2D_TOOLBOX
  /* PC host calibrates physical-oriented raw samples; device SOL stays in the receiver convention. */
  if(fv2d_mirror) d[1]=-d[1];
#endif
  if(!rf_complex_valid(d[0],d[1]))return false;
  measured[channel][i][0]=d[0];measured[channel][i][1]=d[1];return true;
}
const float *pc_rf_value(unsigned channel,unsigned i){return measured[channel][i];}
