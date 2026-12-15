#include <stdio.h>
#include <assert.h>
#include <math.h>
#include "../../NANOVNA_F/tdr_math.h"
static float g[201][2], db[TDR_BINS];
static void echo(unsigned n, double pos, double amp, double phase) {
  for(unsigned i=0;i<n;i++) {
    double p=-2*3.14159265358979323846*i*pos+phase;
    g[i][0]+=amp*cos(p);g[i][1]+=amp*sin(p);
  }
}
static int peak(int lo,int hi) {int k=lo;for(int i=lo+1;i<=hi;i++)if(db[i]>db[k])k=i;return k;}
int main(void) {
  for(unsigned n=21;n<=201;n+=20){
    for(unsigned i=0;i<n;i++)g[i][0]=g[i][1]=0;
    echo(n,.15,.5,.31);assert(tdr_transform(g,n,db));
    assert(peak(0,200)==60&&fabsf(db[60]-20*log10f(.5f))<.003f);
    for(unsigned i=0;i<n;i++){g[i][0]=-g[i][0];g[i][1]=-g[i][1];}
    assert(tdr_transform(g,n,db)&&peak(0,200)==60);
  }
  puts("PASS normalized Hann impulse, positive distance, open/short identical magnitude, different N");
  for(int i=0;i<201;i++)g[i][0]=g[i][1]=0;
  echo(201,.075,.3,1);echo(201,.3,.8,2);
  assert(tdr_transform(g,201,db));assert(peak(0,80)==30&&peak(80,200)==120);
  assert(fabsf(db[30]-20*log10f(.3f))<.02f&&fabsf(db[120]-20*log10f(.8f))<.02f);
  puts("PASS two spatially separated reflections");
  for(int i=0;i<201;i++)g[i][0]=g[i][1]=0;
  assert(tdr_transform(g,201,db));for(int i=0;i<201;i++)assert(db[i]==-160);
  echo(201,0,1,0);assert(tdr_transform(g,201,db)&&peak(0,200)==0&&fabsf(db[0])<.003);
  g[2][0]=NAN;assert(!tdr_transform(g,201,db));assert(!tdr_transform(g,1,db));
  assert(fabsf(tdr_range(1000000,.66f)-49.46575f)<.001f);
  assert(fabsf(tdr_resolution(200000000,.66f)-.4946575f)<.001f);
  puts("PASS load, zero-distance reflection, invalid data, range and nominal resolution");
  /* Synthetic magnitude bins test view preference independently of DFT. */
  float hf[TDR_BINS],vhf[TDR_BINS];
  for(unsigned k=0;k<TDR_BINS;k++) hf[k]=vhf[k]=-160;
  assert(!tdr_detail_preferred(hf,335.36f,3.3536f,vhf,23.007f));
  hf[6]=-8;vhf[87]=-10; /* ~10 m in both views */
  assert(tdr_detail_preferred(hf,335.36f,3.3536f,vhf,23.007f));
  hf[60]=-26; /* 100 m, weaker than primary; must prefer overview */
  assert(!tdr_detail_preferred(hf,335.36f,3.3536f,vhf,23.007f));hf[60]=-160;
  vhf[150]=-4; /* inconsistent strongest reflection */
  assert(!tdr_detail_preferred(hf,335.36f,3.3536f,vhf,23.007f));vhf[150]=-160;
  hf[0]=0; /* launch dominates: no positive evidence of short cable */
  assert(!tdr_detail_preferred(hf,335.36f,3.3536f,vhf,23.007f));hf[0]=-160;
  hf[12]=-6; /* near detail edge, not enough margin */
  assert(!tdr_detail_preferred(hf,335.36f,3.3536f,vhf,23.007f));
  puts("PASS automatic view: short, distant weak echo, load, launch, mismatch, edge ambiguity");
  puts("ALL TDR MATH TESTS PASSED");
}
