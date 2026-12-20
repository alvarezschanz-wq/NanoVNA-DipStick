/* Synthetic native harness for the production sweep in F3 MP2a.
 * GPL-3.0-or-later. No actual RF or storage operation. */
#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <string.h>
#include <stdio.h>
#include <complex.h>
#include <math.h>
#include "../../NANOVNA_F_V2/rf.h"

typedef uint32_t freq_t;
enum { ETERM_ED, ETERM_ES, ETERM_ER };
#define CALSTAT_APPLY 0x100
#define N 3
#define SWEEP_POINTS_MAX 201
static uint32_t frequency0, frequency1, cal_frequency0, cal_frequency1;
static uint16_t sweep_points, cal_sweep_points, cal_status;
static uint32_t sweep_nsamp = 900;
static float cal_data[3][N][2], measured[1][N][2];
static unsigned operation_requested;
static uint32_t commanded;
static float complex physical_gamma;
static unsigned mirror;
#if RF_CAP_ATOMIC_S11
static int fail_at, calls;
#endif
#ifdef DT_FV2D_TOOLBOX
static bool fv2d_mirror;
#endif
#ifdef DT_FV3_TOOLBOX
static int lmx=1;
int rf_v3_lmx(void) { return lmx; }
#endif

static float complex terms(unsigned k, uint32_t f) {
    const float x = (f - 1000000u)/2000000.0f;
    if(k == ETERM_ED) return (0.03f + 0.04f*I) + x*(0.01f - 0.02f*I);
    if(k == ETERM_ES) return (-0.04f + 0.06f*I) + x*(0.02f + 0.01f*I);
    return (0.8f - 0.11f*I) + x*(0.05f + 0.02f*I);
}

static float complex raw_at(uint32_t f) {
    /* Known synthetic three-term model in receiver convention. */
    float complex g = mirror ? conjf(physical_gamma) : physical_gamma;
    return terms(ETERM_ED,f) + terms(ETERM_ER,f)*g/(1.0f-terms(ETERM_ES,f)*g);
}
void rf_set_freq(uint32_t f) { commanded=f; }
int rf_measure_s11(cf_t *g, uint32_t nsamp) {
    (void)nsamp;
#if RF_CAP_ATOMIC_S11
    if(fail_at && ++calls==fail_at) return 0;
#endif
    float complex v=raw_at(commanded);
    g->re=crealf(v); g->im=cimagf(v);
    return 1;
}
static void input_poll(void) { /* valid synthetic acquisition */ }
#include "production_sweep.inc"

static void close_complex(float a[2], float complex b) {
    assert(fabsf(a[0]-crealf(b))<2e-6f);
    assert(fabsf(a[1]-cimagf(b))<2e-6f);
}
static float complex impedance(float a[2]) {
    float complex g=a[0]+a[1]*I;
    return 50.0f*(1.0f+g)/(1.0f-g);
}
static void check_load(float complex z) {
    physical_gamma=(z-50.0f)/(z+50.0f);
    float saved[sizeof cal_data/sizeof(float)];
    memcpy(saved, cal_data, sizeof cal_data);
    /* Existing calibrated grid, and exact legacy RAW when APPLY is off. */
    frequency0=cal_frequency0; frequency1=cal_frequency1;
    sweep_points=cal_sweep_points;
    cal_status=0;
    assert(sweep(false));
    for(int i=0;i<sweep_points;i++) close_complex(measured[0][i],raw_at(getFrequency(i)));
    cal_status=CALSTAT_APPLY;
    assert(sweep(false));
    for(int i=0;i<sweep_points;i++) {
        close_complex(measured[0][i],physical_gamma);
        assert(cabsf(impedance(measured[0][i])-z)<0.001f+0.0003f*cabsf(z));
    }
    /* Interpolated calibration grid: complex ED/ES/ER vary with f. */
    frequency0=1500000; frequency1=2500000;
    assert(sweep(true));
    for(int i=0;i<sweep_points;i++) {
        close_complex(measured[0][i],physical_gamma);
        assert(cabsf(impedance(measured[0][i])-z)<0.001f+0.0003f*cabsf(z));
    }
    assert(!memcmp(saved,cal_data,sizeof cal_data)); /* existing SOL untouched */
}
int main(void) {
#ifdef DT_FV3
    mirror=1;
#else
    mirror=0; /* other targets retain whatever convention they already had */
#endif
    cal_frequency0=1000000;
    cal_frequency1=3000000;
    cal_sweep_points=N;
    for(unsigned k=0;k<3;k++) for(unsigned i=0;i<N;i++) {
        float complex v=terms(k,1000000u+i*1000000u);
        cal_data[k][i][0]=crealf(v); cal_data[k][i][1]=cimagf(v);
    }
    check_load(50.0f);
    check_load(35.0f+75.0f*I);
    check_load(35.0f-75.0f*I);
    /* Open, short: 10000 and 0 ohm test practical near-open/short. */
    check_load(10000.0f);
    check_load(0.0f);
#if RF_CAP_ATOMIC_S11
    float saved[sizeof measured/sizeof(float)]; memcpy(saved,measured,sizeof measured);
    fail_at=2; calls=0; assert(!sweep(false) && rf_sweep_failed && !memcmp(saved,measured,sizeof measured));
    fail_at=0;
#endif
#ifdef DT_FV2D_TOOLBOX
    fv2d_mirror=true; mirror=1;
    check_load(35.0f+75.0f*I); check_load(35.0f-75.0f*I);
    puts("PASS F2D both receiver orientations and atomic failure");
#elif defined(DT_FV3_TOOLBOX)
    lmx=0; frequency0=1000000; frequency1=1010000; cal_frequency0=1000000; cal_frequency1=1010000;
    assert(!sweep(false) && rf_sweep_failed);
    assert(rf_fv3_cal_points(1500000,31000000,201,false)==119);
    assert(rf_fv3_exact_grid(45000000,1300000000,126,false));
    puts("PASS F3 failed point atomicity, duplicate calibration rejection and MAX grids");
#endif
    puts("PASS production sweep: RAW unmodified, same/interpolated SOL, R/X sign, calibration bytes invariant");
}
