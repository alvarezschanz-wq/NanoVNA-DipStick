/* Universal Filter Check pages, included from s21_ui.h. GPL-3.0-or-later. */
#include "filter_math.h"
static char fc_values[8][24];
static const char *fc_mode_name(unsigned t) {
  static const char *const names[]={"AUTO","LPF","HPF","BPF","BRF"};
  return names[t<FC_TYPE_COUNT?t:0];
}
static void fc_uint_unit(char *s,uint32_t v,const char *unit) { strcpy(dt_fmt_uint(s,v),unit); }
static void fc_db_unit(char *s,float v) { strcpy(dt_fmt_fixed(s,v,2)," dB"); }
static void fc_min_db(char *s,float v) { if(v<=FC_FLOOR)strcpy(s,"Floor -160 dB");else fc_db_unit(s,v); }
static void fc_hz(char *s,double v) { if(v>=0&&v<=4294967294.0)fc_uint_unit(s,(uint32_t)(v+0.5)," Hz"); }
static void fc_ratio(char *s,double v) {
  if(!isfinite(v)||v<0)return;
  if(v>=1e9)strcpy(dt_fmt_fixed(s,(float)(v/1e9),1)," G");
  else if(v>=1e6)strcpy(dt_fmt_fixed(s,(float)(v/1e6),1)," M");
  else if(v>=10000)fc_uint_unit(s,(uint32_t)(v+0.5),"");
  else dt_fmt_fixed(s,(float)v,2);
}
static bool fc_model_analysis(fc_result_t *r) {
  return T21.have&&M.chart_n==T21.n&&fc_analyze_mode(M.ca,T21.n,T21.hi-T21.lo,(fc_type_t)T21.filter_type,r);
}
static const char *fc_title(fc_type_t t) {
  static const char *const a[]={"FILTER AUTO","FILTER LPF","FILTER HPF","FILTER BPF","FILTER BRF"};return a[(unsigned)t<FC_TYPE_COUNT?t:FC_AUTO];
}
static void fc_graph_model(void) {
  M.chart=DT_CHART_FILTER;M.title=fc_title((fc_type_t)T21.filter_type);
  fc_result_t r;
  if(fc_model_analysis(&r)) {
    M.title=fc_title(r.type);
    if(r.type==FC_AUTO)M.note="AUTO unclear. Select type.";
    else if(r.reference_valid) {
      M.swr=r.reference_db-3;M.flags=1;
      fc_band_t *b=&r.band[0];
      if(b->valid&&b->high-b->low>=1){
        M.band_lo=T21.lo+(uint32_t)(b->low+0.5);M.band_hi=T21.lo+(uint32_t)(b->high+0.5);
        if(r.type==FC_BRF)M.note=T21.calibrated?"Shaded: rejection band":"RAW: rejection band";
      } else M.note=T21.calibrated?"Missing / multiple -3 dB cuts":"RAW: missing / multiple cuts";
    } else M.note="Need both passbands";
  }
  dt_set_keys("SETUP",DT_KEY_DOWN,DT_KEY_UP,"RESULTS");
}
static void fc_rows(const char *const *labels,unsigned n) {
  M.n_items=n;for(unsigned i=0;i<n;i++)M.items[i]=(dt_item_t){.label=labels[i],.value=fc_values[i]};
}
static void fc_result_page(void) {
  fc_result_t r; bool ok=fc_model_analysis(&r);
  for(unsigned i=0;i<8;i++)strcpy(fc_values[i],"N/A");
  M.screen=DT_SCR_LIST;M.sel=0xff;M.chart_n=0;
  fc_type_t t=ok?r.type:(fc_type_t)T21.filter_type;
  bool single=t==FC_LPF||t==FC_HPF;
  static const char *const summary[]={"Peak freq","Center -3 dB","Peak S21","Insertion loss","BW -3 dB","Loaded Q eq.","Ripple (80%)"};
  static const char *const mono[]={"Peak freq","Cutoff -3 dB","Peak S21","Insertion loss","Ref. S21","Min S21","Ripple (80%)"};
  static const char *const reject[]={"Notch freq","Center -3 dB","Min S21","Notch depth","Reject BW -3","Notch Q eq.","Ref. S21"};
  static const char *const widths[]={"BW -3 dB","BW -6 dB","BW -20 dB","BW -40 dB","BW -60 dB","Shape 60/6","Low -3 dB","High -3 dB"};
  static const char *const reject_widths[]={"BW -3 dB","BW -6 dB","BW -20 dB","BW -40 dB","BW -60 dB","Notch depth","Low -3 dB","High -3 dB"};
  static const char *const cuts[]={"Cut -3 dB","Cut -6 dB","Cut -20 dB","Cut -40 dB","Cut -60 dB","Ref. S21","Min S21","Rel. rejection"};
  static const char *const details[]={"Low dB/dec","High dB/dec","Low dB/oct","High dB/oct","Ref. S21","Min S21","Rel. rejection","Best ins. loss"};
  static const char *const brf_details[]={"Low dB/dec","High dB/dec","Low dB/oct","High dB/oct","Ripple low","Ripple high","Peak S21","Best ins. loss"};
  if(T21.filter==2){M.title=fc_title(t);fc_rows(single?mono:t==FC_BRF?reject:summary,7);}
  else if(T21.filter==3){M.title=single?"FILTER CUTS":t==FC_BRF?"REJECT WIDTHS":"FILTER WIDTHS";fc_rows(single?cuts:t==FC_BRF?reject_widths:widths,8);}
  else{M.title="FILTER DETAIL";fc_rows(t==FC_BRF?brf_details:details,8);}
  if(ok){
    fc_band_t *b=&r.band[0];double bw=b->high-b->low,center=T21.lo+(b->low+b->high)*0.5;
    bool pair=b->valid&&bw>=1&&(t==FC_BPF||t==FC_BRF);
    bool cut=b->valid&&single;
    if(T21.filter==2){
      if(t==FC_BRF){
        if(r.reference_valid){fc_db_unit(fc_values[6],r.reference_db);if(b->valid){fc_uint_unit(fc_values[0],dt_s21_freq(r.notch)," Hz");if(r.notch_db>FC_FLOOR)fc_db_unit(fc_values[3],r.reference_db-r.notch_db);}}
        fc_min_db(fc_values[2],r.notch_db);
      }else{
        fc_uint_unit(fc_values[0],dt_s21_freq(r.peak)," Hz");fc_db_unit(fc_values[2],r.peak_db);
        if(T21.calibrated)fc_db_unit(fc_values[3],-r.peak_db);
        if(r.ripple_valid)fc_db_unit(fc_values[6],r.ripple);
      }
      if(pair){fc_hz(fc_values[1],center);fc_hz(fc_values[4],bw);if(b->right-b->left>=2)fc_uint_unit(fc_values[5],(uint32_t)(center/bw+0.5),"");}
      if(single){if(cut)fc_hz(fc_values[1],T21.lo+(t==FC_LPF?b->high:b->low));if(r.reference_valid)fc_db_unit(fc_values[4],r.reference_db);fc_min_db(fc_values[5],r.notch_db);}
    }else if(T21.filter==3){
      for(unsigned k=0;k<FC_LEVELS;k++)if(r.band[k].valid){
        if(single)fc_hz(fc_values[k],T21.lo+(t==FC_LPF?r.band[k].high:r.band[k].low));
        else if(r.band[k].high-r.band[k].low>=1)fc_hz(fc_values[k],r.band[k].high-r.band[k].low);
      }
      if(single){if(r.reference_valid){fc_db_unit(fc_values[5],r.reference_db);if(r.notch_db>FC_FLOOR)fc_db_unit(fc_values[7],r.reference_db-r.notch_db);}fc_min_db(fc_values[6],r.notch_db);}
      else{
        /* BPF shape factor only. BRF rejection widths decrease with depth. */
        if(t==FC_BPF&&r.band[1].valid&&r.band[4].valid&&r.band[1].high-r.band[1].low>=1&&r.band[4].high-r.band[4].low>=1)
          fc_ratio(fc_values[5],(r.band[4].high-r.band[4].low)/(r.band[1].high-r.band[1].low));
        if(t==FC_BRF&&r.reference_valid&&b->valid&&r.notch_db>FC_FLOOR)fc_db_unit(fc_values[5],r.reference_db-r.notch_db);
        if(pair){fc_hz(fc_values[6],T21.lo+b->low);fc_hz(fc_values[7],T21.lo+b->high);}
      }
    }else{
      float dec,oct;
      if(fc_slope(&r,T21.lo,false,&dec,&oct)){fc_ratio(fc_values[0],dec);fc_ratio(fc_values[2],oct);}
      if(fc_slope(&r,T21.lo,true,&dec,&oct)){fc_ratio(fc_values[1],dec);fc_ratio(fc_values[3],oct);}
      if(t==FC_BRF){if(r.ripple_left_valid)fc_db_unit(fc_values[4],r.ripple_left);if(r.ripple_right_valid)fc_db_unit(fc_values[5],r.ripple_right);fc_db_unit(fc_values[6],r.peak_db);}
      else{if(r.reference_valid){fc_db_unit(fc_values[4],r.reference_db);if(r.notch_db>FC_FLOOR)fc_db_unit(fc_values[6],r.reference_db-r.notch_db);}fc_min_db(fc_values[5],r.notch_db);}
      if(T21.calibrated)fc_db_unit(fc_values[7],-r.peak_db);
    }
  }
  M.note=!ok?(T21.msg?T21.msg:"Waiting for valid sweep"):
    t==FC_AUTO?"AUTO unclear. Choose type in setup.":
    !r.band[0].valid?"Missing / multiple -3 dB cuts.":
    !T21.calibrated?"RAW: loss N/A. Relative results only.":
    T21.filter==4?"Slopes: -3 to -20 dB. Ripple: inner 80%.":
    t==FC_BRF?"Ref: weaker passband peak. N/A if no cut.":
    T21.filter_type==FC_AUTO?"AUTO detected. Relative to peak.":"Relative to peak. N/A if no cut.";
  dt_set_keys("SETUP",T21.filter==2?"WIDTHS":T21.filter==3?"DETAIL":"GRAPH",NULL,NULL);
}
