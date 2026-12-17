/* Drive the actual menu model, input dispatcher, jog, touch and screen renderer. */
static int dt_sim_f1_nav(void) {
  dt_ui_start(); operation_requested=0;dt_ui_draw(REDRAW_ALL);
  expect_view(V_MENU,-1);
  row(M_ADV,DT_MENU_ROW_H);expect_view(V_ADV,-1);
  dt_build_model();
  expect("Advanced exact row count",M.n_items==A_COUNT&&A_COUNT==5
#ifdef DT_F1_TDR
    +1
#endif
  );
  bool duplicate=false;
  for(unsigned i=0;i<M.n_items;i++) if(!strcmp(M.items[i].label,"Filter Check"))duplicate=true;
  expect("No Filter Check shortcut in Advanced",!duplicate);
  expect("Original Advanced entries retained",!strcmp(M.items[A_SMITH].label,"Smith Chart")&&!strcmp(M.items[A_RX].label,"R + jX Chart")&&!strcmp(M.items[A_COAXT].label,"Coax Test"));
  expect("S21 and PC Link retained",!strcmp(M.items[A_S21].label,"Transmission S21")&&!strcmp(M.items[A_PC_LINK].label,"PC Link (USB)"));
#ifdef DT_F1_TDR
  expect("TDR Graph retained",!strcmp(M.items[A_TDR].label,"TDR Graph"));
#endif
  shot("advanced");
  row(A_S21,DT_MENU_ROW_H);expect_view(V_S21_SETUP,0);
  dt_build_model();expect("S21 setup displays both entries",M.n_items==9&&!strcmp(M.items[7].label,"Filter Check")&&!strcmp(M.items[8].label,"Filter type"));
  shot("s21_setup");
  for(unsigned i=1;i<=FC_TYPE_COUNT;i++){row(8,list_row_h());expect("touch selects next filter type",T21.filter_type==i%FC_TYPE_COUNT);}
  row(8,list_row_h());row(8,list_row_h());row(8,list_row_h()); /* BPF */
  row(7,list_row_h());expect_view(V_S21_CHART,-1);expect("Filter graph opened by actual touch",T21.filter==1);
  expect("complete S21 acquisition",dt_s21_sweep(false));dt_ui_draw(REDRAW_PLOT);
  expect("graph identifies BPF",!strcmp(M.title,"FILTER BPF"));shot("filter_graph");
  keyl("RESULTS");expect("results by soft key",T21.filter==2&&M.screen==DT_SCR_LIST);shot("results");
  push();expect("widths by physical central key",T21.filter==3);shot("widths");
  push();expect("detail by physical central key",T21.filter==4);shot("detail");
  keyl("GRAPH");expect("graph again by touch",T21.filter==1);
  keyl("SETUP");expect_view(V_S21_SETUP,-1);keyl("BACK");expect_view(V_ADV,-1);
  row(A_S21,DT_MENU_ROW_H);expect_view(V_S21_SETUP,0);row(6,list_row_h());expect("original S21 chart",T21.filter==0&&M.chart==DT_CHART_S21_DB);push();expect("original phase",M.chart==DT_CHART_S21_PHASE);
  keyl("SETUP");keyl("BACK");row(A_PC_LINK,DT_MENU_ROW_H);expect_view(V_PC_LINK,0);
  /* PC Link modal lives in dipstick.c; this checks only routing into it. */
  dt_go(V_MENU,M_ADV);dt_ui_draw(REDRAW_ALL);push();expect_view(V_ADV,0);
  for(int i=0;i<A_S21;i++)jog(1);
  expect_view(V_ADV,A_S21);push();expect_view(V_S21_SETUP,0);
  for(int i=0;i<7;i++)jog(1);expect_view(V_S21_SETUP,7);push();expect("filter chart by jog + push",U.view==V_S21_CHART&&T21.filter==1);
  long_push();expect_view(V_S21_SETUP,-1);
  expect("no RF calibration writes during navigation",flash_writes==0);
#ifdef DT_F1_TDR
  dt_go(V_ADV,A_TDR);dt_render();row(A_TDR,DT_MENU_ROW_H);expect_view(V_TDR_SETUP,0);
  expect("TDR setup uses cable screen",M.screen==DT_SCR_CABLE&&M.chart==DT_CHART_TDR);
  expect("TDR reports missing SOL",strstr(M.note,"missing")!=NULL);keyl("MEASURE");expect_view(V_TDR_SETUP,0);
  const unsigned sol=CALSTAT_APPLY|CALSTAT_ED|CALSTAT_ES|CALSTAT_ER;
  slots[0]=(properties_t){._cal_frequency0=1500000,._cal_frequency1=31000000,._cal_status=sol,._cal_sweep_points=201};
  slots[1]=(properties_t){._cal_frequency0=45000000,._cal_frequency1=475000000,._cal_status=sol,._cal_sweep_points=201};
  slots[0]._cal_data[0][0][0]=.25f;slots[1]._cal_data[0][0][0]=.75f;
  slot_used[0]=slot_used[1]=true;
  current_props=slots[0];current_props._cal_data[4][200][1]=.123f;
  set_sweep_frequency(ST_START,14000000);set_sweep_frequency(ST_STOP,14500000);set_sweep_points(101);
  properties_t before=current_props, saved0=slots[0], saved1=slots[1];
  unsigned writes_before=sim_cal_writes;
  DT_CFG_FLAGS &= ~(DT_FLAG_VF_CUSTOM|DT_FLAG_VF_B4);DT_CFG_THEME &= 0x0f;
  attached=PART_CABLE;cab_len=10;cab_vf=0.66;cab_k=0;cab_end=1;
  dt_render();expect("both saved SOL shown",!strcmp(M.note,"HF OK | VHF OK | ULTRA optional"));shot("tdr_auto_setup");keyl("COAX");expect("shared coax list",M.coax_open);jog(1);push();expect("coax selected",DT_COAX_IDX==1);
  keyl("CUSTOM");expect("shared VF keypad",M.vf_edit);tap(DT_W*5/6,DT_KP_Y+DT_KP_ROW_H*3/2);tap(DT_W*5/6,DT_KP_Y+DT_KP_ROW_H*3/2);keyl("OK");expect("custom VF selected",dt_vf_on()&&dt_vf_hh()==66);
  keyl("COAX");push();expect("return to named RG58",!dt_vf_on()&&DT_COAX_IDX==0);
  unsigned config_before=config_saves;
  keyl("MEASURE");expect_view(V_TDR_GRAPH,0);
  expect("both exact saved grids captured",TD.curve[0].valid&&TD.curve[1].valid&&sim_tdr_scans[0]==1&&sim_tdr_scans[1]==1&&sim_tdr_lo==45000000&&sim_tdr_hi==475000000&&sim_tdr_n==201&&sim_tdr_cal_tag==.75f);
  expect("TDR restores whole active properties",!memcmp(&current_props,&before,sizeof before));
  expect("short cable prefers detail",TD.view==TDR_VHF);
  dt_ui_draw(REDRAW_PLOT);expect("TDR snapshot not published as ordinary S11",!U.have);
  int peak=TD.curve[1].mk;expect("10m detail peak",fabs(TD.curve[1].range*peak/(TDR_BINS-1)-10)<TD.curve[1].range/(TDR_BINS-1));
  tap(DT_CHART_PX+peak*(DT_CHART_PW-1)/(TDR_BINS-1),DT_CHART_PY+50);expect("touch marker",abs((int)TD.curve[1].mk-peak)<=1);
  jog(1);expect("physical marker",abs((int)TD.curve[1].mk-peak)<=2);
  for(int theme=0;theme<5;theme++){DT_CFG_THEME=theme;dt_render();expect("TDR graph fits graphics arena",!dt_gfx_overflow());}
  DT_CFG_THEME=0;dt_render();shot("tdr_detail_10m");
  keyl("VIEW");expect("overview retained without acquisition",TD.view==TDR_HF&&sim_tdr_scans[0]==1&&sim_tdr_scans[1]==1);shot("tdr_overview_10m");push();expect("physical VIEW",TD.view==TDR_VHF);
  cab_len=100;keyl("SCAN");expect("long cable prefers overview",TD.view==TDR_HF&&TD.curve[1].valid);shot("tdr_overview_100m");
  expect("100m peak",fabs(TD.curve[0].range*TD.curve[0].mk/(TDR_BINS-1)-100)<TD.curve[0].range/(TDR_BINS-1));
  sim_tdr_fail_band=2;keyl("SCAN");expect("failed VHF preserves HF",TD.curve[0].valid&&!TD.curve[1].valid&&TD.view==TDR_HF);expect("failed second sweep restores props",!memcmp(&current_props,&before,sizeof before));
  sim_tdr_fail_band=1;keyl("SCAN");expect("failed HF leaves detail with warning",!TD.curve[0].valid&&TD.curve[1].valid&&TD.view==TDR_VHF&&strstr(M.note,"One band")!=NULL);
  sim_tdr_fail=true;keyl("SCAN");expect_view(V_TDR_SETUP,0);expect("both failed invalidates snapshots",!TD.curve[0].valid&&!TD.curve[1].valid&&!memcmp(&current_props,&before,sizeof before));sim_tdr_fail=false;sim_tdr_fail_band=0;
  slots[1]._cal_sweep_points=101;keyl("MEASURE");expect("101-point exact SOL",TD.curve[1].valid&&sim_tdr_points[1]==101);long_push();slots[1]=saved1;
  slots[1]._cal_sweep_points=3;keyl("MEASURE");expect("undersized SOL rejected",TD.curve[0].valid&&!TD.curve[1].valid);long_push();slots[1]=saved1;
  slots[1]._reserved=DT_CAL_STARTER;keyl("MEASURE");expect("starter SOL rejected, HF remains",TD.curve[0].valid&&!TD.curve[1].valid);long_push();slots[1]=saved1;
  slot_used[0]=false;keyl("MEASURE");expect("missing HF leaves detail only",!TD.curve[0].valid&&TD.curve[1].valid);long_push();slot_used[0]=true;
  current_props=slots[1];current_props._frequency0=140000000;current_props._frequency1=150000000;current_props._sweep_points=101;before=current_props;
  keyl("MEASURE");expect("both bands with VHF active",TD.curve[0].valid&&TD.curve[1].valid&&!memcmp(&current_props,&before,sizeof before));long_push();
  expect("both stored records unchanged and no cal writes",sim_cal_writes==writes_before&&!memcmp(&slots[0],&saved0,sizeof saved0)&&!memcmp(&slots[1],&saved1,sizeof saved1));
  expect("measurement and view changes do not save config",config_saves==config_before);
  /* ULTRA is optional and only exact dedicated SOL qualifies. */
  slots[4]=(properties_t){._cal_frequency0=DT_TDR_WIDE_LO,._cal_frequency1=DT_TDR_WIDE_HI,._cal_status=sol,._cal_sweep_points=201};
  slot_used[4]=true; properties_t saved4=slots[4];
  expect("wide SOL excluded from ordinary band lookup",dt_cal_slot_for(500000000,600000000)<0);
  dt_render();expect("ULTRA saved SOL shown",strstr(M.note,"ULTRA OK")!=NULL);
  cab_len=5;keyl("MEASURE");expect("all three exact grids captured",TD.curve[0].valid&&TD.curve[1].valid&&TD.curve[2].valid&&sim_tdr_lo==DT_TDR_WIDE_LO&&sim_tdr_hi==DT_TDR_WIDE_HI&&sim_tdr_n==201);
  expect("ULTRA does not displace initial validated view",TD.view!=TDR_ULTRA);
  unsigned total=sim_tdr_scans[0]+sim_tdr_scans[1]+sim_tdr_scans[2];
  for(int j=0;j<3&&TD.view!=TDR_ULTRA;j++)keyl("VIEW");
  expect("ULTRA view without acquisition",TD.view==TDR_ULTRA&&total==sim_tdr_scans[0]+sim_tdr_scans[1]+sim_tdr_scans[2]);
  expect("5m ULTRA peak",fabs(TD.curve[2].range*TD.curve[2].mk/(TDR_BINS-1)-5)<TD.curve[2].range/(TDR_BINS-1));
  expect("ULTRA experimental label",strstr(M.note,"Experimental")!=NULL);shot("tdr_ultra_5m");
  /* Test real zoom dispatch, saved spectrum, restored view and failure path. */
  cab_len=1.04;keyl("SCAN");for(int j=0;j<3&&TD.view!=TDR_ULTRA;j++)keyl("VIEW");
  dt_build_model();expect("subsample peak estimate",fabs(M.r-1.04)<.003);shot("tdr_exp_full");
  unsigned nzoom=sim_tdr_scans[2];T21.have=1;
  keyl("ZOOM");expect("zoom reacquires only selected band",TD.zn==201&&sim_tdr_scans[2]==nzoom+1&&TD.view==TDR_ULTRA&&!T21.have);
  expect("zoom restores active S11 properties",!memcmp(&current_props,&before,sizeof before));
  dt_build_model();expect("zoom first span four nominal resolutions",fabs(M.cab_len-M.swr-4*M.x)<.0001);shot("tdr_exp_zoom1");
  sim_sweep(); /* overwrite ordinary S11 buffer, not the cached zoom spectrum */
  keyl("ZOOM");dt_build_model();expect("zoom second span one nominal resolution, no RF",fabs(M.cab_len-M.swr-M.x)<.0001&&sim_tdr_scans[2]==nzoom+1&&fabs(M.r-1.04)<.002);
  shot("tdr_exp_zoom2");expect("zoom fits graphics arena",!dt_gfx_overflow());
  jog(1);keyl("PEAK");dt_build_model();expect("peak resets marker in zoom",fabs(M.r-1.04)<.002);
  long_push();expect("back restores full snapshot without RF",!TD.zn&&TD.view==TDR_ULTRA&&sim_tdr_scans[2]==nzoom+1&&TD.curve[2].valid);
  sim_tdr_fail_band=4;keyl("ZOOM");expect("failed zoom retains prior curve and properties",!TD.zn&&TD.curve[2].valid&&!memcmp(&current_props,&before,sizeof before));sim_tdr_fail_band=0;
  float saved_curve[TDR_BINS];memcpy(saved_curve,TD.curve[2].db,sizeof saved_curve);
  sim_tdr_invalid=true;keyl("ZOOM");sim_tdr_invalid=false;
  expect("invalid RF zoom preserves full curve and properties",!TD.zn&&TD.curve[2].valid&&!memcmp(saved_curve,TD.curve[2].db,sizeof saved_curve)&&!memcmp(&current_props,&before,sizeof before));
  keyl("ZOOM");expect("zoom recovers after invalid RF data",TD.zn==201);long_push();
  expect("zoom never saves calibration",sim_cal_writes==writes_before&&!memcmp(&slots[4],&saved4,sizeof saved4));
  sim_tdr_fail_band=4;keyl("SCAN");expect("failed ULTRA preserves validated views",TD.curve[0].valid&&TD.curve[1].valid&&!TD.curve[2].valid);sim_tdr_fail_band=0;long_push();
  expect("CAL banner remains OK during calibrated sweeps",sim_tdr_cal_banner_ok);
  expect("ULTRA restores active props and all SOL records",!memcmp(&current_props,&before,sizeof before)&&!memcmp(&slots[4],&saved4,sizeof saved4)&&sim_cal_writes==writes_before);
  dt_go(V_CAL_SETUP,DT_CAL_PRESETS);dt_render();expect("explicit wide calibration choice warns about slot 4",strstr(M.items[DT_CAL_PRESETS].label,"slot 4")&&strstr(M.note,"Replaces"));
  slots[4]._cal_frequency1=460000000; /* Existing This band only SOL. */
  properties_t old4=slots[4];dt_select();dt_render();
  expect("conflicting SOL requires explicit confirmation",U.view==V_CAL_SETUP&&U.del_armed&&!strcmp(M.keys[3],"CONFIRM")&&!memcmp(&slots[4],&old4,sizeof old4)&&sim_cal_writes==writes_before);
  dt_select();expect("wide SOL wizard uses exact 45-1300 grid",U.view==V_CAL_STEP&&frequency0==DT_TDR_WIDE_LO&&frequency1==DT_TDR_WIDE_HI&&sweep_points==201);
  /* Exercise the real save route without a physical kit; simulator cal_done only sets APPLY. */
  cal_frequency0=frequency0;cal_frequency1=frequency1;cal_sweep_points=sweep_points;cal_status=sol;U.cal_step=2;dt_cal_advance();
  expect("wide wizard writes only explicit slot 4",sim_cal_writes==writes_before+1&&slots[4]._cal_frequency0==DT_TDR_WIDE_LO&&slots[4]._cal_frequency1==DT_TDR_WIDE_HI&&!memcmp(&slots[0],&saved0,sizeof saved0)&&!memcmp(&slots[1],&saved1,sizeof saved1));
  dt_back();current_props=before;
  int oldband=dt_band;dt_band=0;dt_go(V_CAL_SETUP,DT_CAL_CHOICES);dt_render();
  expect("ordinary band option warns about existing ULTRA",strstr(M.items[DT_CAL_CHOICES].label,"ULTRA")!=NULL);
  dt_select();dt_render();expect("reverse conflict requires confirmation",U.view==V_CAL_SETUP&&U.del_armed&&!strcmp(M.keys[3],"CONFIRM"));dt_back();
  expect("cancel preserves wide SOL",slots[4]._cal_frequency1==DT_TDR_WIDE_HI&&sim_cal_writes==writes_before+1);
  dt_band=oldband;dt_go(V_TDR_SETUP,0);dt_render();
  keyl("BACK");expect_view(V_ADV,A_TDR);expect("TDR does not write results Flash",flash_writes==0);row(A_PC_LINK,DT_MENU_ROW_H);expect_view(V_PC_LINK,0);
#endif
  const uint8_t id[]={0,0x80,0};dt_fv2_set_lcd(id);dt_go(V_ABOUT,0);dt_build_model();
#ifdef DT_F1_TDR
  expect("About build identity",strstr(M.version,"V0.4.0-RC3")!=NULL);
  dt_render();expect("About fits graphics arena",!dt_gfx_overflow());shot("about_rc3");
#else
  expect("About build identity",strstr(M.version,"V0.4-RFa2d")!=NULL);
#endif
  static const int compact_help[] = {V_MENU,V_ADV,V_S21_SETUP,V_S21_CHART
#ifdef DT_F1_TDR
    ,V_TDR_SETUP,V_TDR_GRAPH
#endif
  };
  for(unsigned i=0;i<sizeof compact_help/sizeof compact_help[0];i++) {
    T21.filter=compact_help[i]==V_S21_CHART;
    U.help_from=compact_help[i]; U.view=V_HELP; dt_render();
    expect("compact help fits without clipping",!dt_gfx_overflow()&&!dt_help_clipped);
  }
  printf("%s: %d failure(s)\n",fails?"FAILED":"ALL F1 NAVIGATION TESTS PASSED",fails);return fails!=0;
}
