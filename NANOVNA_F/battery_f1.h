/* BAT4: BAT3 F1-only battery telemetry plus voltage EMA. GPL-3.0-or-later.
 * The divider is identified at boot, never during normal measurement. */
#pragma once
#include <stdint.h>

enum { BAT3_UNKNOWN=0, BAT3_HALF=2, BAT3_ELEVENTH=11 };
enum { BAT3_KEEP=0, BAT3_PULLUP, BAT3_RESTORED };
#define BAT3_N 16u
#define BAT3_VREF_MV 1200u
#define BAT3_INTERVAL_MS 2000u

typedef struct {
  uint32_t mv, pin, vdda, adc, ref, profile, pa15;
} bat3_info_t;

/* Startup only: two nominal single-cell divider ranges, not a board ID. */
static inline unsigned bat3_profile(unsigned pin) {
  if (pin>=1350u && pin<=2225u) return BAT3_HALF;
  if (pin>=244u && pin<=400u) return BAT3_ELEVENTH;
  return BAT3_UNKNOWN;
}

static inline unsigned bat3_voltage(unsigned pin, unsigned profile) {
  if (profile==BAT3_HALF) return pin*2u;
  if (profile==BAT3_ELEVENTH) return (pin*111u+5u)/10u;
  return 0;
}

/* Same number of samples on both ADCs. VREFINT is used only as a
 * conversion reference, not a noise/plausibility threshold.
 * A reference under one mean ADC count cannot be used as a divisor;
 * this also bounds all 32-bit products, including the x11.1 multiplier. */
static inline int bat3_decode(bat3_info_t *s, unsigned adc_sum, unsigned ref_sum) {
  s->adc=(adc_sum+BAT3_N/2u)/BAT3_N;
  s->ref=(ref_sum+BAT3_N/2u)/BAT3_N;
  if (ref_sum<BAT3_N) return 0;
  s->pin=(adc_sum*BAT3_VREF_MV+ref_sum/2u)/ref_sum;
  s->vdda=(4095u*BAT3_N*BAT3_VREF_MV+ref_sum/2u)/ref_sum;
  return 1;
}

/* BAT4 EMA, alpha=1/8. Q4 (1/16 mV) avoids integer-mV deadband.
 * The maximum decoded x11.1 voltage is 54545400 mV, so its Q4
 * representation, signed delta and rounded update fit in int32_t.
 * Zero is unavailable: keep the estimator, but the caller displays N/A. */
static inline uint32_t bat3_ema_update(uint32_t q4, unsigned mv) {
  if (!mv) return q4;
  uint32_t target=mv*16u;
  if (!q4) return target; /* no artificial ramp on the first valid reading */
  int32_t delta=(int32_t)target-(int32_t)q4;
  return (uint32_t)((int32_t)q4+(delta+(delta>=0?4:-4))/8);
}

static inline unsigned bat3_ema_mv(uint32_t q4) {
  return (q4+8u)/16u;
}

/* Voltage-derived estimate, not a fuel gauge (same scale as BAT1/BAT2). */
static inline int bat3_percent(unsigned mv) {
  if (!mv) return -1;
  if (mv<=3200u) return 0;
  if (mv>=4200u) return 100;
  return (int)((mv-3200u)/10u);
}

int bat3_read_mv(void);
const bat3_info_t *bat3_info(void);
