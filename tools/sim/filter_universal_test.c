/* Independent mathematical regression of the exact production header. */
#include <assert.h>
#include <stdio.h>
#include <math.h>
#ifdef LOCAL_OVERLAY
#include "../overlay/NANOVNA_F/filter_math.h"
#else
#include "../../NANOVNA_F/filter_math.h"
#endif
static void near(double a,double b,double tol){if(fabs(a-b)>tol){fprintf(stderr,"got %.12g expected %.12g\n",a,b);assert(0);}}
static void expect(const float *d,unsigned n,unsigned span,fc_type_t type,fc_result_t *r){
  assert(fc_analyze_mode(d,n,span,type,r));assert(r->valid&&r->reference_valid&&r->type==type);
  assert(r->band[0].valid&&!r->band[0].split);
  assert(fc_analyze_mode(d,n,span,FC_AUTO,r)&&r->type==type&&r->band[0].valid);
}
int main(void){
  float d[201];fc_result_t r;float dec,oct;
  for(unsigned i=0;i<201;i++)d[i]=-2-fmaxf(0,((float)i-50))*0.5f;
  expect(d,201,2000,FC_LPF,&r);near(r.band[0].high,560,1e-6);near(r.band[1].high,620,1e-6);near(r.band[2].high,900,1e-6);near(r.band[4].high,1700,1e-6);
  assert(fc_slope(&r,1000,true,&dec,&oct)&&!fc_slope(&r,1000,false,&dec,&oct));near(dec,17/log10(1900.0/1560.0),.001);near(oct,17/log2(1900.0/1560.0),.001);assert(r.ripple_valid);
  puts("PASS LPF: AUTO, five cutoffs, slope and visible passband ripple");
  for(unsigned i=0;i<201;i++)d[i]=-2-fmaxf(0,150-(float)i)*0.5f;
  expect(d,201,2000,FC_HPF,&r);near(r.band[0].low,1440,1e-6);near(r.band[4].low,300,1e-6);
  assert(fc_slope(&r,1000,false,&dec,&oct)&&!fc_slope(&r,1000,true,&dec,&oct));near(dec,17/log10(2440.0/2100.0),.001);
  puts("PASS HPF: AUTO, one ascending crossing, slope");
  for(unsigned i=0;i<201;i++)d[i]=-10-0.75f*fabsf((float)i-100);
  expect(d,201,2000,FC_BPF,&r);near(r.band[0].low,960,1e-6);near(r.band[0].high,1040,1e-6);near(r.band[4].high-r.band[4].low,1600,1e-6);near((r.band[4].high-r.band[4].low)/(r.band[1].high-r.band[1].low),10,1e-6);
  assert(r.ripple_valid&&fc_slope(&r,4431000,false,&dec,&oct));assert(dec>1e5);assert(fc_analyze(d,201,2000,&r)&&r.type==FC_BPF);
  puts("PASS BPF: legacy API, AUTO, crossings, shape factor, narrowband slope");
  for(unsigned i=0;i<201;i++)d[i]=-2-fmaxf(0,80-fabsf((float)i-100));
  expect(d,201,2000,FC_BRF,&r);near(r.reference_db,-2,1e-6);near(r.notch_db,-82,1e-6);assert(r.notch==100);near(r.band[0].low,230,1e-6);near(r.band[0].high,1770,1e-6);near(r.band[4].high-r.band[4].low,400,1e-6);assert(r.ripple_left_valid&&r.ripple_right_valid);
  for(unsigned i=0;i<100;i++)d[i]-=5;
  expect(d,201,2000,FC_BRF,&r);near(r.reference_db,-7,1e-6);assert(r.band[0].low<r.band[0].high);
  puts("PASS BRF: AUTO, weaker-passband reference, unequal sides, notch widths, separate ripple");
  for(unsigned i=0;i<201;i++)d[i]=-10;
  assert(fc_analyze_mode(d,201,2000,FC_AUTO,&r)&&r.type==FC_AUTO&&!r.reference_valid);
  for(unsigned i=0;i<FC_LEVELS;i++)assert(!r.band[i].valid);
  assert(fc_analyze(d,201,2000,&r)&&!r.band[0].valid);
  for(unsigned i=0;i<201;i++)d[i]=-80;
  d[50]=-1;d[150]=-2;
  assert(fc_analyze_mode(d,201,2000,FC_AUTO,&r)&&r.type==FC_AUTO);
  assert(fc_analyze(d,201,2000,&r)&&r.band[0].split&&!r.band[0].valid);
  float short_db[]={-6,0,-6};assert(fc_analyze(short_db,3,5,&r));near(r.band[0].low,1,1e-6);near(r.band[0].high,3.5,1e-6);
  assert(fc_analyze_mode(short_db,3,5,FC_AUTO,&r)&&r.type==FC_AUTO);
  assert(!fc_analyze(short_db,3,1,&r));assert(!fc_analyze_mode(short_db,3,5,(fc_type_t)255,&r));assert(!fc_analyze(NULL,3,5,&r));
  d[0]=NAN;assert(!fc_analyze(d,201,2000,&r));d[0]=INFINITY;assert(!fc_analyze(d,201,2000,&r));
  for(unsigned i=0;i<201;i++)d[i]=-160;
  assert(!fc_analyze(d,201,2000,&r));
  for(unsigned i=0;i<201;i++)d[i]=-159+fmaxf(0,9-fabsf((float)i-100));
  assert(fc_analyze(d,201,2000,&r)&&r.band[0].valid&&!r.band[2].valid);
  puts("PASS invalid samples, flat/multi-band ambiguity, coarse/nonuniform integer grid, clipped floor, incomplete sweep");
  puts("ALL UNIVERSAL FILTER MATH TESTS PASSED");return 0;
}
