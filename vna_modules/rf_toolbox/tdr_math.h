#ifndef DT_TDR_MATH_H
#define DT_TDR_MATH_H
#include <stdbool.h>
#include <math.h>
#define TDR_BINS 201
#define TDR_PI 3.14159265358979323846f
#define TDR_C 299792458.0f
/* Uniform frequency grid. Remove carrier phase (magnitude is invariant).
 * Positive delay: inverse transform uses +j phase. Hann coherent gain
 * normalization preserves the amplitude of a single ideal reflection.
 * Display 0 .. half of the periodic distance, with 201 samples independent
 * of true resolution. Output dB, floor is numerical, not sensitivity. */
/* lo, hi are fractions of the displayed half-period; evaluate the original
 * complex spectrum directly, not an interpolation of the magnitude chart. */
static __attribute__((noinline,noclone)) bool tdr_transform_region(const float g[][2], unsigned n, float out[TDR_BINS], float lo, float hi) {
  if (n<3 || n>201 || !(lo>=0 && hi<=1 && hi>lo)) return false;
  for (unsigned i=0;i<n;i++)
    if (!isfinite(g[i][0]) || !isfinite(g[i][1]) || fabsf(g[i][0])>1000 || fabsf(g[i][1])>1000) return false;
  const float cw=cosf(2*TDR_PI/(n-1)), sw=sinf(2*TDR_PI/(n-1));
  const float norm=2.0f/(n-1);
  for (unsigned k=0;k<TDR_BINS;k++) {
    float a=TDR_PI*(lo+(hi-lo)*k/(TDR_BINS-1)), c=cosf(a), s=sinf(a);
    float pr=1, pi=0, wr=1, wi=0, re=0, im=0;
    for (unsigned i=0;i<n;i++) {
      float w=0.5f*(1-wr), x=g[i][0], y=g[i][1];
      re+=w*(x*pr-y*pi); im+=w*(x*pi+y*pr);
      float t=pr*c-pi*s; pi=pr*s+pi*c; pr=t;
      t=wr*cw-wi*sw; wi=wr*sw+wi*cw; wr=t;
    }
    re*=norm; im*=norm;
    out[k]=10*log10f(fmaxf(re*re+im*im,1e-16f));
  }
  return true;
}
static inline bool tdr_transform(const float g[][2], unsigned n, float out[TDR_BINS]) {
  return tdr_transform_region(g,n,out,0,1);
}
/* Three-point log-magnitude vertex. Only a strict, finite local maximum
 * above the displayed floor; never extrapolate or refine flat/noisy floors.
 * This is an estimate, not a bound on position error or a second echo. */
static __attribute__((noinline,noclone)) float tdr_peak_offset(const float db[TDR_BINS], unsigned k) {
  if (!k || k>=TDR_BINS-1) return 0;
  float l=db[k-1],c=db[k],r=db[k+1],a=l+r-2*c;
  if (!(c>=l && c>=r && c>-80 && a<-.001f) || !isfinite(a)) return 0;
  return .5f*(l-r)/a;
}
static float tdr_range(unsigned step, float vf) { return TDR_C*vf/(4.0f*step); }
static float tdr_resolution(unsigned span, float vf) { return TDR_C*vf/(2.0f*span); }
/* Initial view heuristic, NOT an alias detector or cable length estimator.
 * Prefer detail only with a clear HF peak away from launch, no significant
 * HF energy near/beyond the detail limit, and consistent VHF peak.
 * Thresholds are conservative display heuristics, not sensitivity specs. */
static inline bool tdr_detail_preferred(const float hf[TDR_BINS],float hr,float res,
                                        const float vhf[TDR_BINS],float vr) {
  unsigned h=0,v=0;
  for(unsigned k=1;k<TDR_BINS;k++) {
    if(hf[k]>hf[h]) h=k;
    if(vhf[k]>vhf[v]) v=k;
  }
  float d=hr*h/(TDR_BINS-1), e=vr*v/(TDR_BINS-1);
  if(hf[h]<-45 || vhf[v]<-45 || d<res || fabsf(d-e)>2*res || d+2*res>=vr) return false;
  float threshold=fmaxf(-45,hf[h]-25);
  for(unsigned k=0;k<TDR_BINS;k++)
    if(hr*k/(TDR_BINS-1)+res>=vr && hf[k]>=threshold) return false;
  return true;
}
#endif
