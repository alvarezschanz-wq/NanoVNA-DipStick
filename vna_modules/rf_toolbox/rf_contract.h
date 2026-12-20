/* Shared RF acquisition contract. GPL-3.0-or-later.
 * Limits below are the installed firmware's nominal command limits, not
 * guaranteed/calibrated RF performance. No runtime driver table or storage. */
#pragma once
#include <stdbool.h>
#include <stdint.h>
#include <math.h>
#include "rf_capabilities.h"

#define RF_F1_MIN_HZ 50000u
#define RF_F1_MAX_HZ 1300000000u
#define RF_F1_PC_MIN_POINTS 2u
#define RF_F1_PC_MAX_POINTS 201u
#define RF_F1_PC_RANGE_TEXT "50000..1300000000 Hz, 2..201"
#define RF_F1_PC_INFO_TEXT "50 kHz - 1300 MHz; 201 points; S11 S21"
#define RF_FV2_MIN_HZ 50000u
#define RF_FV2_MAX_HZ 3000000000u
#define RF_FV3_MIN_HZ 50000u
#define RF_FV3_MAX_HZ 3000000000u
#define RF_H4_MIN_HZ 600u
#define RF_H4_MAX_HZ 2700000000u
#define RF_LOCAL_MIN_POINTS 21u
#define RF_LOCAL_MAX_POINTS 201u

#if defined(DT_F1)
#define RF_TARGET_MIN_HZ RF_F1_MIN_HZ
#define RF_TARGET_MAX_HZ RF_F1_MAX_HZ
#elif defined(DT_FV3)
#define RF_TARGET_MIN_HZ RF_FV3_MIN_HZ
#define RF_TARGET_MAX_HZ RF_FV3_MAX_HZ
#elif defined(DT_FV2)
#define RF_TARGET_MIN_HZ RF_FV2_MIN_HZ
#define RF_TARGET_MAX_HZ RF_FV2_MAX_HZ
#elif defined(NANOVNA_F303)
#define RF_TARGET_MIN_HZ RF_H4_MIN_HZ
#define RF_TARGET_MAX_HZ RF_H4_MAX_HZ
#endif

/* S11 and forward S21 are complex, dimensionless DUT/ref ratios. Drivers
 * return raw samples (no SOL/ISO/THRU). A zero return means NO usable point;
 * a successful return still needs a finite complex sample. Corrected data
 * require calibration matching the channel and effective frequency grid.
 * A failed point/aborted scan must not be committed as a completed sweep.
 * Never interpret a failed measurement's zero substitute as a real DUT. */
typedef enum { RF_CHANNEL_S11 = 0, RF_CHANNEL_S21 = 1 } rf_channel_t;
typedef enum { RF_RAW = 0, RF_CORRECTED = 1 } rf_correction_t;
static inline bool rf_complex_valid(float re, float im) {
  return isfinite(re) && isfinite(im);
}

/* F1/F2/F3 nominal integer-Hz grid: inclusive endpoints, floor at each index.
 * H4 retains its separate NanoVNA-D rounded-grid implementation. */
static inline uint32_t rf_grid_hz(uint32_t lo, uint32_t hi, unsigned n, unsigned i) {
  return lo + (uint32_t)((uint64_t)(hi-lo)*i/(n>1?n-1:1));
}
static inline bool rf_grid_valid(uint32_t lo, uint32_t hi, unsigned n,
                                uint32_t min_hz, uint32_t max_hz,
                                unsigned min_points, unsigned max_points) {
  return lo>=min_hz && hi<=max_hz && hi>lo &&
         n>=min_points && n<=max_points && n>=2 && hi-lo>=n-1;
}
/* Step zero means either repeated Hz or a nonuniform/invalid grid. */
static inline uint32_t rf_uniform_step(uint32_t lo, uint32_t hi, unsigned n) {
  return n>=2 && hi>lo && (hi-lo)%(n-1)==0 ? (hi-lo)/(n-1) : 0;
}
/* Digitally commanded RF only, not proof of PLL lock or actual frequency.
 * V3 MAX2870 rounds across the WHOLE band (also on Si5351 below LOW_LIMIT).
 * V3 LMX and other targets have no additional rounding at this interface;
 * underlying PLL quantization/lock/phase convention still need hardware tests. */
static inline uint32_t rf_fv3_effective_hz(uint32_t requested, bool lmx) {
  if (lmx) return requested;
  uint32_t rounded = (requested+5000u)/10000u*10000u; /* valid within 3 GHz */
  return rounded<RF_FV3_MIN_HZ ? RF_FV3_MIN_HZ : rounded;
}
/* A future V3 TDR must validate the *effective*, not nominal, grid. */
static inline uint32_t rf_fv3_uniform_step(uint32_t lo, uint32_t hi, unsigned n, bool lmx) {
  if (!rf_grid_valid(lo,hi,n,RF_FV3_MIN_HZ,RF_FV3_MAX_HZ,2,RF_LOCAL_MAX_POINTS)) return 0;
  uint32_t prev=rf_fv3_effective_hz(lo,lmx);
  uint32_t next=rf_fv3_effective_hz(rf_grid_hz(lo,hi,n,1),lmx);
  if(next<=prev) return 0;
  uint32_t step=next-prev;
  for(unsigned i=2;i<n;i++) {
    prev=next; next=rf_fv3_effective_hz(rf_grid_hz(lo,hi,n,i),lmx);
    if(next<=prev || next-prev!=step) return 0;
  }
  return step;
}

/* Actual commanded grid; exact endpoints for calibrated transmission and TDR. */
static inline uint32_t rf_fv3_grid_hz(uint32_t lo,uint32_t hi,unsigned n,unsigned i,bool lmx) {
  return rf_fv3_effective_hz(rf_grid_hz(lo,hi,n,i),lmx);
}
static inline bool rf_fv3_exact_grid(uint32_t lo,uint32_t hi,unsigned n,bool lmx) {
  return rf_fv3_effective_hz(lo,lmx)==lo && rf_fv3_effective_hz(hi,lmx)==hi &&
    rf_fv3_uniform_step(lo,hi,n,lmx)!=0;
}
static inline unsigned rf_fv3_cal_points(uint32_t lo,uint32_t hi,unsigned max,bool lmx) {
  lo=rf_fv3_effective_hz(lo,lmx); hi=rf_fv3_effective_hz(hi,lmx);
  for(unsigned n=max;n>=RF_LOCAL_MIN_POINTS;n--)
    if(rf_fv3_exact_grid(lo,hi,n,lmx)) return n;
  return 0;
}
static inline bool rf_fv3_distinct_grid(uint32_t lo,uint32_t hi,unsigned n,bool lmx) {
  if(!rf_grid_valid(lo,hi,n,RF_FV3_MIN_HZ,RF_FV3_MAX_HZ,2,RF_LOCAL_MAX_POINTS)) return false;
  for(unsigned i=1;i<n;i++)
    if(rf_fv3_grid_hz(lo,hi,n,i,lmx)<=rf_fv3_grid_hz(lo,hi,n,i-1,lmx)) return false;
  return true;
}
