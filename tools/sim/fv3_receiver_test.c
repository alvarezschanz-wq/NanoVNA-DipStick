/* Production switch/gain/ratio harness: simulated ADC extrema and I/Q. */
#include <assert.h>
#include <stdio.h>
#include <stddef.h>
#include "../../NANOVNA_F_V2/rf.h"
enum { GPIOA, GPIOC };
static unsigned pins[2];
static void pin_set(int port,unsigned p,int val) {
  if(val) pins[port]|=1u<<p; else pins[port]&=~(1u<<p);
}
#define PIN_SET(a,b,c) pin_set(a,b,c)
#define PIN_HI(a,b) pin_set(a,b,1)
#define PIN_LO(a,b) pin_set(a,b,0)
#define SETTLE 300
#define SETTLE_GAIN 1500
static unsigned rd, adc_dead, fault, calls, seen[4][3];
static unsigned adc_wr(void) { return 0; }
static void adc_skip(unsigned n) { (void)n; }
static unsigned path(void) {
  if((pins[GPIOC]&0x38)==8 && !(pins[GPIOA]&0x22)) return 0; /* REF */
  if((pins[GPIOC]&0x38)==0 && !(pins[GPIOA]&0x22)) return 1; /* DUT */
  assert((pins[GPIOC]&0x38)==0x30 && (pins[GPIOA]&0x22)==0x22);
  return 2; /* PORT 2 */
}
static void adc_acc(unsigned n, cf_t *z,int *lo,int *hi) {
  assert(n%10==0);
  unsigned g=((pins[GPIOC]&2)?2:0)+((pins[GPIOC]&4)?1:0), p=path(); seen[g][p]++;calls++;
  float a=(float)(1u<<g); *lo=1100;*hi=2900;
  /* Ratio ref = 100+j50, DUT=.5+j0, THRU=.5-j.25. */
  *z=p==0?(cf_t){100*a,50*a}:p==1?(cf_t){50*a,25*a}:(cf_t){62.5f*a,0};
  if(p==2 && (g>=2 || fault==2)) {*lo=0;*hi=4095;}
  if(fault==1 && p==2) adc_dead=1;
  if(fault==3 && p==0) *z=(cf_t){0,0};
}
#include "receiver.inc"
int main(void) {
  cf_t z; gain=3;sw_gain(gain);
  assert(rf_measure_s21(&z,900));assert(path()==1 && gain==1);
  assert(fabsf(z.re-.5f)<1e-6 && fabsf(z.im+.25f)<1e-6);
  for(int g=1;g<=3;g++) for(int p=0;p<3;p++) assert(seen[g][p]==1);
  assert(calls==9);
  assert(rf_measure_s11(&z,900) && path()==1 && fabsf(z.re-.5f)<1e-6);
  fault=1;assert(!rf_measure_s21(&z,900)&&path()==1);
  fault=2;assert(!rf_measure_s21(&z,900)&&path()==1&&gain==0);
  fault=3;assert(!rf_measure_s21(&z,900)&&path()==1);
  puts("PASS F3 GPIO sequence, same gain for REF/DUT/PORT2, backoff on PORT2 clipping, restore, timeout and missing reference");
}
