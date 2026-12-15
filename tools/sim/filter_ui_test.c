/* Fixture for production UI model and original DipStick list renderer.
 * Synthetic S21, no RF or Flash. GPL-3.0-or-later. */
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "dt_screens.h"
#ifdef LOCAL_OVERLAY
#include "../overlay/NANOVNA_F/filter_math.h"
#else
#include "../../NANOVNA_F/filter_math.h"
#endif
static dt_model_t M;
static struct { unsigned n,filter,filter_type,have,calibrated;uint32_t lo,hi;const char *msg; } T21;
static uint32_t dt_s21_freq(unsigned i){return T21.lo+fc_offset(T21.hi-T21.lo,T21.n,i);}
static void dt_set_keys(const char *a,const char *b,const char *c,const char *d){M.keys[0]=a;M.keys[1]=b;M.keys[2]=c;M.keys[3]=d;M.keys[4]=NULL;}
#ifdef LOCAL_OVERLAY
#include "../overlay/NANOVNA_F/filter_ui.h"
#else
#include "../../NANOVNA_F/filter_ui.h"
#endif
static uint8_t arena[8020+(sizeof(void *)-4)*2*150] __attribute__((aligned(4)));
static uint16_t pixels[DT_DW*16];
static void flush(int y,int h,const uint16_t *p){(void)y;(void)h;(void)p;}
static void fill(fc_type_t type,unsigned theme) {
  memset(&M,0,sizeof M);M.theme=theme;M.battery=87;M.cal=T21.calibrated;M.help=1;M.chart_n=T21.n;
  M.f0=T21.lo;M.f1=T21.hi;
  for(unsigned i=0;i<T21.n;i++){
    float x=(float)i;
    M.ca[i]=type==FC_LPF?-2-fmaxf(0,x-50)*.5f:type==FC_HPF?-2-fmaxf(0,150-x)*.5f:
      type==FC_BRF?-2-fmaxf(0,80-fabsf(x-100)):-10-.75f*fabsf(x-100);
  }
}
static void render_list(void){
  assert(M.n_items<=DT_LIST_MAX && M.screen==DT_SCR_LIST);
  for(unsigned i=0;i<M.n_items;i++){
    int sum=18+dt_text_width(&dt_font_big,M.items[i].label)+dt_text_width(&dt_font_small,M.items[i].value)+14;
    if(sum>DT_W-5){fprintf(stderr,"overlap %s: %s (%d)\n",M.items[i].label,M.items[i].value,sum);assert(0);}
  }
  dt_gfx_set_memory(arena,sizeof arena);dt_screen_build(&M);assert(!dt_gfx_overflow());
  dt_gfx_render(0,DT_H,pixels,sizeof pixels/sizeof pixels[0],flush);
  assert(dt_key_at(&M,DT_W/4)==1&&dt_key_at(&M,3*DT_W/4)==0);
}
int main(void){
  T21.n=201;T21.lo=4431000;T21.hi=4433000;T21.have=1;T21.calibrated=1;
  for(unsigned theme=0;theme<5;theme++)for(unsigned type=FC_LPF;type<=FC_BRF;type++){
    T21.filter_type=FC_AUTO;T21.filter=1;fill(type,theme);fc_graph_model();
    assert(M.chart==DT_CHART_FILTER&&M.flags&&M.band_hi>M.band_lo&&!strcmp(M.title,fc_title(type)));
    assert(M.band_lo>=T21.lo&&M.band_hi<=T21.hi);
    if(type==FC_LPF)assert(M.band_lo==T21.lo);
    if(type==FC_HPF)assert(M.band_hi==T21.hi);
    if(type==FC_BRF)assert(strstr(M.note,"rejection"));
    for(unsigned page=2;page<=4;page++){
      T21.filter=page;fill(type,theme);fc_result_page();
      assert(!strcmp(M.keys[1],page==2?"WIDTHS":page==3?"DETAIL":"GRAPH"));
      if(page==2){assert(!strcmp(M.title,fc_title(type)));assert(strcmp(M.items[1].value,"N/A"));}
      render_list();
    }
  }
  T21.filter_type=FC_BPF;T21.calibrated=0;T21.filter=2;fill(FC_BPF,0);fc_result_page();assert(!strcmp(M.items[3].value,"N/A"));
  T21.have=0;fill(FC_BPF,0);fc_result_page();for(unsigned i=0;i<M.n_items;i++)assert(!strcmp(M.items[i].value,"N/A"));
  T21.have=1;T21.filter_type=FC_AUTO;fill(FC_BPF,0);for(unsigned i=0;i<T21.n;i++)M.ca[i]=-10;fc_result_page();assert(!strcmp(M.title,"FILTER AUTO"));assert(!strcmp(M.items[1].value,"N/A"));
  T21.lo=1299998000;T21.hi=1300000000;T21.calibrated=1;T21.filter_type=FC_BPF;
  for(unsigned page=2;page<=4;page++){T21.filter=page;fill(FC_BPF,0);fc_result_page();render_list();}
  puts("PASS universal UI model: AUTO and 4 types, 5 themes, 3 list pages, key geometry, RAW/N/A, GHz formatting and original list renderer");
}
