/* Synthetic Rev.D receiver pin-state/complex acquisition test. GPL-3.0-or-later. */
#include <assert.h>
#include <stdio.h>
#include "../../NANOVNA_F_V2/rf.h"
#define GPIOA 0
#define GPIOB 1
#define GPIOC 2
static unsigned pins[3];
#define PIN_SET(p,n,v) do { if(v) pins[p]|=1u<<(n);else pins[p]&=~(1u<<(n)); } while(0)
#define PIN_LO(p,n) PIN_SET(p,n,0)
#define PIN_HI(p,n) PIN_SET(p,n,1)
static unsigned rd,adc_dead,clip_ref,clip_thr,dead_thr,zero_ref;
#define SETTLE 100
static unsigned adc_wr(void){return 0;}
static void adc_skip(unsigned n){(void)n;}
static void adc_acc(unsigned n,cf_t*z,int*lo,int*hi){
  (void)n;
  unsigned a=pins[0]&(1u<<5), b=pins[1]&1u,c=pins[2]&24u;
  *lo=100;*hi=3900;
  if(a&&!b&&c==16){*z=(cf_t){4,2}; if(clip_ref)*hi=4095;if(zero_ref)*z=(cf_t){0,0};}
  else if(a&&!b&&!c){*z=(cf_t){1,3};}
  else if(!a&&b&&!c){*z=(cf_t){3,-4}; if(clip_thr)*lo=0;if(dead_thr)adc_dead=1;}
  else assert(!"unexpected route");
}
#include "receiver.inc"
int main(void) {
  cf_t g;
  assert(rf_measure_s11(&g,900) && fabsf(g.re-.5f)<1e-6f && fabsf(g.im-.5f)<1e-6f);
  assert(rf_measure_s21(&g,900) && fabsf(g.re-.2f)<1e-6f && fabsf(g.im+1.1f)<1e-6f);
  assert((pins[0]&32) && !(pins[1]&1) && !(pins[2]&24));
  clip_ref=1;assert(!rf_measure_s11(&g,900)&&!rf_measure_s21(&g,900));clip_ref=0;
  clip_thr=1;assert(!rf_measure_s21(&g,900));clip_thr=0;
  dead_thr=1;assert(!rf_measure_s21(&g,900));dead_thr=0;
  zero_ref=1;assert(!rf_measure_s11(&g,900)&&!rf_measure_s21(&g,900));
  puts("PASS F2D production REF/DUT/PORT2 routing, complex ratios, clipping, timeout and zero reference");
}
