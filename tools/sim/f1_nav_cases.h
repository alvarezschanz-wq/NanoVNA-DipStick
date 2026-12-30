/* Drive the actual menu model, input dispatcher, jog, touch and screen renderer. */
extern int dt_gfx_test_text(const char *s,int color);
static void ux2_confidence_tests(void) {
  const unsigned sol=CALSTAT_APPLY|CALSTAT_ED|CALSTAT_ES|CALSTAT_ER;
  unsigned writes=sim_cal_writes;
  memset(slot_used,0,sizeof slot_used);
  dt_band=-1; cal_status=0; set_sweep_points(101);
  set_sweep_frequency(ST_START,14000000); set_sweep_frequency(ST_STOP,14500000);
  dt_go(V_MENU,M_CHECK);dt_render();keyl("BACK");expect_view(V_GROUPS,0);
  dt_cal_begin(1);cal_data[0][0][0]=.987f;dt_back();
  expect("UX2 cancel from first start leaves RAW and original grid",!dt_cal_ok()&&frequency0==14000000&&frequency1==14500000&&sweep_points==101&&!U.have&&sim_cal_writes==writes);
  slots[0]=(properties_t){._cal_frequency0=1500000,._cal_frequency1=31000000,._cal_status=sol,._cal_sweep_points=201,._frequency0=1500000,._frequency1=31000000,._sweep_points=201};
  slots[0]._cal_data[0][0][0]=.25f;slots[0]._cal_data[2][100][1]=-.3f;slot_used[0]=true;
  slots[1]=(properties_t){._cal_frequency0=45000000,._cal_frequency1=475000000,._cal_status=sol,._cal_sweep_points=201,._frequency0=45000000,._frequency1=475000000,._sweep_points=201,._reserved=DT_CAL_STARTER};
  slot_used[1]=true;
  load_properties(0);set_sweep_points(101);set_sweep_frequency(ST_START,14000000);set_sweep_frequency(ST_STOP,14500000);
  dt_go(V_CAL_SETUP,0);dt_render();
  expect("UX2 exact own preset green, starter and absent warned",M.items[0].value_good&&!M.items[0].value_warn&&!M.items[1].value_good&&M.items[1].value_warn&&M.items[2].value_warn);shot("ux2_cal_setup");
  dt_cal_begin(1);expect("UX2 checkpoint identifies previous SOL",ux2_sol.slot==0);
  cal_data[0][0][0]=.9f;cal_data[2][100][1]=.7f;U.cal_step=1;U.cal_done=1;U.have=true;
  dt_back();expect("UX2 cancel reloads exact saved SOL, grid and clears stale result",dt_cal_ok()&&cal_frequency0==1500000&&frequency0==14000000&&frequency1==14500000&&sweep_points==101&&!memcmp(cal_data,slots[0]._cal_data,sizeof cal_data)&&!U.have&&sim_cal_writes==writes);
  expect_view(V_CAL_SETUP,1);
  dt_cal_begin(1);cal_data[0][0][0]=.5f;dt_render();keyl("BACK");expect("UX2 soft BACK restores saved SOL without write",dt_cal_ok()&&frequency0==14000000&&!memcmp(cal_data,slots[0]._cal_data,sizeof cal_data)&&sim_cal_writes==writes);
  dt_cal_begin(1);slot_used[0]=false;dt_back();
  expect("UX2 missing checkpoint slot fails closed",!dt_cal_ok()&&frequency0==14000000&&frequency1==14500000&&sim_cal_writes==writes);
  slot_used[0]=true;load_properties(0);
  dt_go(V_CAL_SETUP,1);dt_build_model();expect("UX2 selected preset banner follows STARTER",M.cal==2);
  dt_go(V_CAL_SETUP,2);dt_build_model();expect("UX2 selected absent preset banner follows NO CAL",M.cal==0);
  dt_band=0;dt_view_range(dt_band,&slots[4]._cal_frequency0,&slots[4]._cal_frequency1);
  slots[4]._cal_status=sol;slots[4]._cal_sweep_points=201;slots[4]._reserved=0;slot_used[4]=true;
  expect("UX2 custom calibration label reflects exact band",!strcmp(dt_band_cal_label(dt_band,4),"BAND ONLY"));slot_used[4]=false;
  dt_band=0;dt_select_band(dt_band);dt_go(V_MENU,M_CHECK);U.have=true;dt_back();
  expect("UX2 BACK reselects actual band and invalidates previous sweep",U.view==V_CHECK&&!U.have&&dt_cal_ok());
  /* Check Tune: calibrated -> uncovered -> starter -> calibrated. */
  dt_tune_reset();U.tune_f=14200000;dt_tune_apply();expect("UX2 Tune uses HF SOL",U.tune_cal==0&&dt_cal_ok());
  U.tune_f=42000000;dt_tune_apply();expect("UX2 Tune uncovered point disables correction",U.tune_cal<0&&!dt_cal_ok());
  dt_go(V_TUNE,0);U.tune_have=1;U.tune_swr=1.42f;U.tune_r=50;U.tune_x=0;dt_render();
  expect("UX2 Tune NO CAL model",M.cal==0&&M.uncal&&!M.stars);
  U.tune_f=146000000;dt_tune_apply();U.tune_have=1;U.tune_swr=1.42f;dt_render();expect("UX2 Tune STARTER model",M.cal==2&&!M.stars);
  U.tune_f=14200000;dt_tune_apply();expect("UX2 Tune recovers valid correction",U.tune_cal==0&&dt_cal_ok());
  /* Drive real renderer for a known 1.42 reading and open flag, across themes. */
  bool verdict_ok=true,rough_ok=true,arena_ok=true;
  for(int screen=0;screen<2;screen++)for(int theme=0;theme<DT_THEME_COUNT;theme++)for(int state=0;state<3;state++) {
    memset(&M,0,sizeof M);M.screen=screen?DT_SCR_TUNE:DT_SCR_CHECK;M.title=screen?"TUNE":"ANTENNA CHECK";M.theme=theme;
    M.cal=state;M.battery=83;M.uncal=state==0;M.flags=DTM_VALID;M.swr=M.t_swr=1.42f;M.r=M.t_r=50;M.target=M.f_dip=M.tune_f=14200000;M.tune_best=1.42f;M.stars=5;
    M.tune_step=10000;M.f0=14000000;M.f1=14500000;M.keys[0]="MENU";M.keys[1]="CAL";
    dt_screen_build(&M);
    if(state==1) verdict_ok &= dt_gfx_test_text("GOOD",dt_themes[theme].good)&&dt_gfx_test_text("1.42",dt_themes[theme].strong);
    else rough_ok &= !dt_gfx_test_text("GOOD",-1)&&!dt_gfx_test_text("OK",-1)&&!dt_gfx_test_text("HIGH",-1)&&!dt_gfx_test_text("ON TARGET",-1)&&dt_gfx_test_text(state==2?"STARTER":"NO CAL",-1)&&dt_gfx_test_text("1.42",dt_themes[theme].muted);
    arena_ok &= !dt_gfx_overflow();
    if(theme==0&&state==0){dt_gfx_render(0,DT_H,spi_buffer,SPI_BUFFER_SIZE,dt_flush);shot(screen?"ux2_tune_nocal":"ux2_antenna_nocal");}
    if(theme==0&&state==2){dt_gfx_render(0,DT_H,spi_buffer,SPI_BUFFER_SIZE,dt_flush);shot(screen?"ux2_tune_starter":"ux2_antenna_starter");}
    if(state!=1){M.flags|=DTM_OPEN;dt_screen_build(&M);rough_ok &= !dt_gfx_test_text("No load",-1)&&dt_gfx_test_text("---",dt_themes[theme].muted);arena_ok &= !dt_gfx_overflow();}
  }
  expect("UX2 real rendering retains calibrated GOOD across themes",verdict_ok);
  expect("UX2 real rendering hides verdicts for rough and open flags across themes",rough_ok);
  expect("UX2 all confidence renders fit graphics arena",arena_ok);
  expect("UX2 no calibration Flash writes in added tests",sim_cal_writes==writes);
  dt_go(V_MENU,0);
}
static void ux3_units_tests(void) {
  unsigned writes=sim_cal_writes;
  int saves=config_saves;
  uint8_t flags=DT_CFG_FLAGS, theme=DT_CFG_THEME, band=DT_CFG_BAND;
  DT_CFG_FLAGS |= DT_FLAG_METRES;
  dt_go(V_MENU,M_ADV);dt_render();
  expect("UX3 main label and rightmost exit",!strcmp(M.items[M_ADV].label,"RF Toolbox")&&dt_key_at(&M,DT_W-1)==0);shot("ux3_main");
  row(M_ADV,DT_MENU_ROW_H);dt_render();expect("UX3 tool menu order and rightmost exit",!strcmp(M.title,"RF TOOLBOX")&&A_PC_LINK==A_COUNT-1&&A_S21<A_PC_LINK&&dt_key_at(&M,DT_W-1)==0);
#ifdef DT_F1_TDR
  expect("UX3 TDR beside other S11 tools",A_TDR==A_COAXT+1&&A_S21==A_TDR+1);
#endif
  shot("ux3_toolbox");
  dt_go(V_SETTINGS,S_UNITS);dt_render();
  expect("UX3 Settings global units row",M.n_items==7&&!strcmp(M.items[S_UNITS].label,"Units")&&!strcmp(M.items[S_UNITS].value,"Metric"));shot("ux3_settings_metric");
  keyl("CHANGE");dt_build_model();expect("UX3 CHANGE writes existing flag once",!(DT_CFG_FLAGS&DT_FLAG_METRES)&&config_saves==saves+1&&!strcmp(M.items[S_UNITS].value,"Imperial")&&((DT_CFG_FLAGS^flags)&~DT_FLAG_METRES)==0&&DT_CFG_THEME==theme&&DT_CFG_BAND==band);shot("ux3_settings_imperial");
  dt_go(V_CABLE,0); U.cab.flags=DT_CABLE_VALID;U.cab.delay=2*4.65f/(DT_C_MPS*.66f);U.cab_tbl[0]=.465f;DT_CFG_THEME&=15;DT_CFG_FLAGS&=~DT_FLAG_VF_CUSTOM;dt_render();
  expect("UX3 Cable Check imperial main, no local units",M.cab_feet&&!strcmp(M.keys[2],"TABLE")&&!strcmp(M.keys[3],"MEASURE")&&!M.keys[4]&&dt_gfx_test_text("ft",-1));shot("ux3_cable_ft");
  keyl("TABLE");expect("UX3 loss table imperial",U.view==V_CABLE_TBL&&strstr(M.items[0].value,"/100ft")!=NULL);keyl("BACK");expect_view(V_CABLE,0);
  dt_go(V_COAXT,0);U.cx_step=0;U.cx_len10=0;U.cx_lstep=0;dt_render();jog(1);dt_build_model();
  expect("UX3 imperial length step exactly 0.1 ft",U.cx_len10==3048&&!strcmp(M.cx_len,"0.1")&&fabsf(dt_cx_len_m()-.03048f)<1e-7f);
  U.cx_len10=1524000;U.cx.delay=2*15.24f/(DT_C_MPS*.66f);dt_render();expect("UX3 50 ft physical length",!strcmp(M.cx_len,"50.0")&&fabsf(M.cx_vf-.66f)<1e-5f);
  dt_go(V_SETTINGS,S_UNITS);dt_render();keyl("CHANGE");dt_go(V_COAXT,0);dt_render();
  expect("UX3 converted physical length no quantization drift",U.cx_len10==1524000&&!strcmp(M.cx_len,"15.24")&&fabsf(M.cx_vf-.66f)<1e-5f);shot("ux3_coax_metric");
  U.cx_step=3;dt_render();expect("UX3 result has AGAIN USE VF, no unit shortcut",!strcmp(M.keys[1],"AGAIN")&&!strcmp(M.keys[2],"USE VF")&&!M.keys[3]);keyl("AGAIN");expect("UX3 AGAIN returns length step",U.cx_step==0);
  for(int i=0;i<20;i++){dt_go(V_SETTINGS,S_UNITS);dt_render();keyl("CHANGE");}
  expect("UX3 repeated changes preserve physical length",U.cx_len10==1524000&&(DT_CFG_FLAGS&DT_FLAG_METRES));
  dt_go(V_COAXT,0);U.cx_step=0;U.cx_lstep=0;dt_render();jog(1);expect("UX3 metric length step exactly 0.1 m",U.cx_len10==1534000);jog(-1);expect("UX3 inverse edit exact",U.cx_len10==1524000);
  U.cx_len10=3048;dt_render();expect("UX3 short converted length not displayed as zero",!strcmp(M.cx_len,"0.030"));
  dt_go(V_CABLE,0);dt_render();expect("UX3 Cable Check metric main",!M.cab_feet&&dt_gfx_test_text("m",-1));shot("ux3_cable_m");keyl("TABLE");expect("UX3 loss table metric",strstr(M.items[0].value,"/100m")!=NULL);
  bool fit=true;
  for(int t=0;t<DT_THEME_COUNT;t++) {
    DT_CFG_THEME=(DT_CFG_THEME&0xf0)|t;
    for(int m=0;m<2;m++) {
      if(m) DT_CFG_FLAGS|=DT_FLAG_METRES; else DT_CFG_FLAGS&=~DT_FLAG_METRES;
      dt_go(V_SETTINGS,S_UNITS);dt_render();fit &= !dt_gfx_overflow()&&dt_gfx_test_text(m?"Metric":"Imperial",-1);
      dt_go(V_COAXT,0);U.cx_step=0;U.cx_len10=99990000;dt_render();
      fit &= !dt_gfx_overflow()&&M.cx_len&&dt_text_width(&dt_font_huge,M.cx_len)+20+dt_text_width(&dt_font_big,M.cx_unit)<DT_W;
      dt_go(V_CABLE,0);dt_render();fit &= !dt_gfx_overflow()&&dt_gfx_test_text(m?"m":"ft",-1);
    }
  }
  expect("UX3 both units render in all five themes, maximum Coax length fits",fit);
  U.help_from=V_SETTINGS;U.view=V_HELP;dt_render();expect("UX3 Settings help fits",!dt_gfx_overflow()&&!dt_help_clipped);
  expect("UX3 unit changes save only once per explicit change",config_saves==saves+22);
  expect("UX3 no SOL Flash writes",sim_cal_writes==writes);
  DT_CFG_FLAGS=flags;DT_CFG_THEME=theme;DT_CFG_BAND=band;dt_go(V_MENU,0);
}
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
  expect("TDR Analyzer retained",!strcmp(M.items[A_TDR].label,"TDR Analyzer"));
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
  for (int i = 0; i < 7; i++) {
    jog(1);
  }
  expect_view(V_S21_SETUP, 7);
  push();
  expect("filter chart by jog + push", U.view == V_S21_CHART && T21.filter == 1);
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
  DT_CFG_FLAGS|=DT_FLAG_METRES;
  dt_render();expect("subsample peak estimate",fabs(M.r-1.04)<.003);shot("tdr_exp_full");
  float marker_si=M.r,res_si=M.x,range_si=M.cab_len; char label[32];
  dt_cat(dt_fmt_fixed(label,M.r,M.flags?3:2)," m");expect("UX3 TDR metric marker text",dt_gfx_test_text(label,-1));
  DT_CFG_FLAGS&=~DT_FLAG_METRES;dt_render();
  dt_cat(dt_fmt_fixed(label,marker_si*3.28084f,M.flags?3:2)," ft");
  expect("UX3 TDR imperial display only",M.cab_feet&&M.r==marker_si&&M.x==res_si&&M.cab_len==range_si&&dt_gfx_test_text(label,-1));
  dt_cat(dt_fmt_fixed(label,range_si*3.28084f,2)," ft");expect("UX3 TDR imperial axis",dt_gfx_test_text(label,-1));shot("ux3_tdr_ft");
  DT_CFG_FLAGS|=DT_FLAG_METRES;dt_render();shot("ux3_tdr_m");
  unsigned nzoom=sim_tdr_scans[2];T21.have=1;
  keyl("ZOOM");expect("zoom reacquires only selected band",TD.zn==201&&sim_tdr_scans[2]==nzoom+1&&TD.view==TDR_ULTRA&&!T21.have);
  expect("zoom restores active S11 properties",!memcmp(&current_props,&before,sizeof before));
  dt_build_model();expect("zoom first span four nominal resolutions",fabs(M.cab_len-M.swr-4*M.x)<.0001);shot("tdr_exp_zoom1");
  sim_sweep(); /* overwrite ordinary S11 buffer, not the cached zoom spectrum */
  keyl("ZOOM");dt_build_model();expect("zoom second span one nominal resolution, no RF",fabs(M.cab_len-M.swr-M.x)<.0001&&sim_tdr_scans[2]==nzoom+1&&fabs(M.r-1.04)<.002);
  shot("tdr_exp_zoom2");expect("zoom fits graphics arena",!dt_gfx_overflow());
  float zl=M.swr,zh=M.cab_len;marker_si=M.r;res_si=M.x;
  DT_CFG_FLAGS&=~DT_FLAG_METRES;dt_render();
  dt_cat(dt_fmt_fixed(label,zl*3.28084f,3)," ft");bool left_ok=dt_gfx_test_text(label,-1);
  dt_cat(dt_fmt_fixed(label,zh*3.28084f,3)," ft");bool right_ok=dt_gfx_test_text(label,-1);
  char *rp=dt_cat(label,"VF ");rp=dt_fmt_fixed(rp,M.cab_vf,2);rp=dt_cat(rp,"   Res~ ");dt_cat(dt_fmt_fixed(rp,res_si*3.28084f,2)," ft");
  expect("UX3 TDR zoom both axes and resolution converted, no RF",left_ok&&right_ok&&dt_gfx_test_text(label,-1)&&M.swr==zl&&M.cab_len==zh&&M.r==marker_si&&sim_tdr_scans[2]==nzoom+1);shot("ux3_tdr_zoom_ft");
  DT_CFG_FLAGS|=DT_FLAG_METRES;dt_render();shot("ux3_tdr_zoom_m");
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
#if defined(DT_F1_BAT3)
  expect("About build identity",strstr(M.version,"V0.4.0")!=NULL && strstr(M.version,"V0.4.0-")==NULL);
  dt_render(); expect("About fits graphics arena",!dt_gfx_overflow()); shot("about_v040");
  {
    uint8_t theme=DT_CFG_THEME;
    bool all=true, clean_about=true;
    for (int i=0;i<DT_THEME_COUNT;i++) {
      DT_CFG_THEME=i;
      sim_battery=(bat3_info_t){4200,2100,3300,2606,1489,BAT3_HALF,BAT3_KEEP};
      dt_go(V_MENU,0);dt_ui_draw(REDRAW_ALL);
      all &= M.battery==100 && dt_gfx_test_text("100%",-1);
      sim_battery=(bat3_info_t){4090,2045,3300,2538,1489,BAT3_HALF,BAT3_KEEP};
      dt_ui_draw(REDRAW_BATTERY);
      all &= M.battery==89 && dt_gfx_test_text("89%",-1);
      dt_go(V_SETTINGS,S_ABOUT);dt_ui_draw(REDRAW_ALL);
      all &= M.battery==89 && dt_gfx_test_text("89%",-1);
      dt_go(V_ABOUT,0);dt_ui_draw(REDRAW_ALL);
      all &= M.battery==89 && dt_gfx_test_text("BAT RAW 4090mV x2 PA15 KEEP",-1) &&
             dt_gfx_test_text("PC0 2045mV VDDA 3300mV",-1) && !dt_gfx_overflow();
      clean_about &= dt_gfx_test_text("Independent build",-1) &&
                     !dt_gfx_test_text("Enjoying DipStick? Scan to say thanks:",-1) &&
                     !dt_gfx_test_text("Buy me a coffee",-1) &&
                     !dt_gfx_test_text("YouTube: Dude Tested",-1);
      if(i==0)shot("bat4_unplugged");
      unsigned flushes=sim_bat_flushes;
      dt_ui_draw(REDRAW_BATTERY);
      all &= sim_bat_flushes==flushes; /* same reading: no screen repaint */
      sim_battery.adc++; /* raw count changes without a percent change */
      dt_ui_draw(REDRAW_BATTERY);
      all &= sim_bat_flushes>flushes && M.battery==89 &&
             dt_gfx_test_text("ADC 2539 REF 1489",-1);
      sim_battery.mv=0;sim_battery.pin=0;sim_battery.adc=0;sim_battery.vdda=0;sim_battery.ref=0;
      dt_ui_draw(REDRAW_BATTERY);
      all &= M.battery==-1 && dt_gfx_test_text("--%",-1) &&
             dt_gfx_test_text("BAT RAW N/A x2 PA15 KEEP",-1);
      sim_battery=(bat3_info_t){4088,2044,3300,2536,1489,BAT3_HALF,BAT3_KEEP};
      dt_ui_draw(REDRAW_BATTERY);
      all &= M.battery==88 && dt_gfx_test_text("88%",-1);
      sim_battery=(bat3_info_t){3952,356,3300,442,1489,BAT3_ELEVENTH,BAT3_PULLUP};
      dt_ui_draw(REDRAW_BATTERY);
      all &= M.battery==75 && dt_gfx_test_text("BAT RAW 3952mV x11.1 PA15 PU",-1) && !dt_gfx_overflow();
      if(i==0)shot("bat4_x11_1");
    }
    expect("BAT3 live unplug, menu, About, single fault/recovery, unchanged reading and both profiles in five themes",all);
    expect("RF Toolbox About: independent build, no promotional QR labels in five themes",clean_about);
    sim_battery=(bat3_info_t){3950,1975,3300,2451,1489,BAT3_HALF,BAT3_KEEP};
    DT_CFG_THEME=theme;
  }
#elif defined(DT_F1_TDR)
  expect("About build identity",strstr(M.version,"V0.4.0")!=NULL && strstr(M.version,"V0.4.0-")==NULL);
  dt_render();expect("About fits graphics arena",!dt_gfx_overflow());shot("about_rc3");
#else
  expect("About build identity",strstr(M.version,"V0.4-RFa2d")!=NULL);
#endif
#ifdef DT_F1_BAT3
  {
    bool stable=true;
    uint8_t theme=DT_CFG_THEME;
    for(int i=0;i<DT_THEME_COUNT;i++){
      DT_CFG_THEME=i;
      sim_battery_filtered_mv=4045; /* inject cached filtered voltage from the driver */
      sim_battery=(bat3_info_t){4030,2015,3300,2500,1489,BAT3_HALF,BAT3_KEEP};
      dt_go(V_MENU,0);dt_ui_draw(REDRAW_ALL);
      stable &= M.battery==84 && dt_gfx_test_text("84%",-1);
      sim_battery.mv=4060;sim_battery.pin=2030;
      dt_go(V_SETTINGS,S_ABOUT);dt_ui_draw(REDRAW_ALL);
      stable &= M.battery==84 && dt_gfx_test_text("84%",-1);
      dt_go(V_ABOUT,0);dt_ui_draw(REDRAW_ALL);
      stable &= M.battery==84 && dt_gfx_test_text("BAT RAW 4060mV x2 PA15 KEEP",-1) && !dt_gfx_overflow();
      sim_battery.mv=4030;sim_battery.pin=2015;
      dt_ui_draw(REDRAW_BATTERY);
      stable &= M.battery==84 && dt_gfx_test_text("BAT RAW 4030mV x2 PA15 KEEP",-1);
      if(i==0)shot("bat4_filtered");
      dt_go(V_MENU,0);dt_ui_draw(REDRAW_ALL);
      stable &= M.battery==84 && dt_gfx_test_text("84%",-1);
    }
    expect("BAT4 percentage uses filtered voltage, About shows raw, stable across menu changes (five themes)",stable);
    sim_battery_filtered_mv=-1;
    sim_battery=(bat3_info_t){3950,1975,3300,2451,1489,BAT3_HALF,BAT3_KEEP};
    DT_CFG_THEME=theme;
  }
#endif
  ux2_confidence_tests();
  ux3_units_tests();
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
