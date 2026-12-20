/* F1 harmonic/gain profile; generic interpolation lives in RF Toolbox. */
#pragma once
#include "../vna_modules/rf_toolbox/s21_math.h"
static inline int s21_interp(const float (*v)[2], unsigned n, uint32_t lo, uint32_t hi, uint32_t f, float out[2]) {
  const uint32_t edge[]={270000000u,540000000u,810000000u};
  return rf_s21_interp(v,n,lo,hi,f,out,edge,sizeof edge/sizeof edge[0]);
}
