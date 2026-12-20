/* Common forward transmission calibration. GPL-3.0-or-later. */
#pragma once
#include <math.h>
#include <stdint.h>
#include "rf_contract.h"
static inline float s21_power(const float x[2]) { return x[0]*x[0]+x[1]*x[1]; }
static inline int s21_correct(const float raw[2], const float iso[2], const float thru[2], float out[2]) {
  float r=raw[0]-iso[0], i=raw[1]-iso[1], d=s21_power(thru);
  if (!isfinite(d) || d < 1e-20f) return 0;
  out[0]=(r*thru[0]+i*thru[1])/d;
  out[1]=(i*thru[0]-r*thru[1])/d;
  return isfinite(out[0]) && isfinite(out[1]);
}
static inline int rf_s21_interp(const float (*v)[2], unsigned n, uint32_t lo, uint32_t hi, uint32_t f, float out[2], const uint32_t *edge, unsigned edge_count) {
  if (n<2 || hi<=lo || f<lo || f>hi) return 0;
  uint64_t p=(uint64_t)(f-lo)*(n-1); uint32_t span=hi-lo;
  unsigned a=(unsigned)(p/span); unsigned b=a+1<n?a+1:a;
  uint32_t fa=lo+(uint32_t)((uint64_t)span*a/(n-1)), fb=lo+(uint32_t)((uint64_t)span*b/(n-1));
  /* Integer sweep frequencies are rounded down. Honor an exact calibration point. */
  if (f==fb) { a=b; fa=fb; }
  float t=fb==fa?0:(float)(f-fa)/(fb-fa);
  /* Do not interpolate across a hardware gain/harmonic boundary. */
  if (t>0 && t<1) for (unsigned k=0;k<edge_count;k++) if (fa<=edge[k] && fb>edge[k]) return 0;
  for (int j=0;j<2;j++) out[j]=v[a][j]+t*(v[b][j]-v[a][j]);
  return isfinite(out[0]) && isfinite(out[1]);
}
