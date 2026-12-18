/* BAT3 divider math, using synthetic ADC data. GPL-3.0-or-later. */
#include <assert.h>
#include <stdio.h>
#include "../../NANOVNA_F/battery_f1.h"

int main(void) {
  unsigned n=0;
  for (unsigned vb=3200;vb<=4200;vb+=25) {
    for (unsigned vdda=2800;vdda<=3600;vdda+=40) {
      for (unsigned p=BAT3_HALF;p<=BAT3_ELEVENTH;p+=9) {
        bat3_info_t s={0};
        unsigned pin=p==BAT3_HALF?vb/2u:(vb*10u+55u)/111u;
        unsigned adc=(pin*4095u+vdda/2u)/vdda;
        unsigned ref=(1200u*4095u+vdda/2u)/vdda;
        assert(bat3_decode(&s,adc*BAT3_N,ref*BAT3_N));
        assert(bat3_profile(s.pin)==p);
        unsigned actual=bat3_voltage(s.pin,p);
        assert(actual+20>=vb && actual<=vb+20);
        n++;
      }
    }
  }
  assert(bat3_profile(0)==BAT3_UNKNOWN && bat3_profile(243)==BAT3_UNKNOWN);
  assert(bat3_profile(244)==BAT3_ELEVENTH && bat3_profile(400)==BAT3_ELEVENTH);
  assert(bat3_profile(401)==BAT3_UNKNOWN && bat3_profile(1349)==BAT3_UNKNOWN);
  assert(bat3_profile(1350)==BAT3_HALF && bat3_profile(2225)==BAT3_HALF);
  assert(bat3_profile(2226)==BAT3_UNKNOWN);
  assert(bat3_voltage(2000,BAT3_UNKNOWN)==0);
  assert(bat3_voltage(356,BAT3_ELEVENTH)==3952);
  assert(bat3_voltage(1300,BAT3_HALF)==2600); /* no classifier in conversion */
  assert(bat3_percent(0)==-1 && bat3_percent(3200)==0 && bat3_percent(4090)==89);
  assert(bat3_percent(4200)==100 && bat3_percent(4500)==100);
  bat3_info_t s={0};
  assert(!bat3_decode(&s,1000,0));
  assert(!bat3_decode(&s,1000,15));
  assert(bat3_decode(&s,4095u*BAT3_N,BAT3_N)); /* extreme nonzero numerical input fits */
  assert(bat3_voltage(s.pin,BAT3_ELEVENTH)==54545400u);
  uint32_t q4=bat3_ema_update(0,4060);
  assert(q4==4060u*16u && bat3_ema_mv(q4)==4060);
  q4=bat3_ema_update(q4,4030);
  assert(q4==64900u && bat3_ema_mv(q4)==4056);
  for (int i=0;i<120;i++)q4=bat3_ema_update(q4,4030);
  assert(bat3_ema_mv(q4)==4030);
  for (int i=0;i<120;i++)q4=bat3_ema_update(q4,4031);
  assert(bat3_ema_mv(q4)==4031); /* no integer-mV deadband */
  assert(bat3_ema_update(q4,0)==q4);
  q4=bat3_ema_update(0,54545400u);
  assert(bat3_ema_mv(q4)==54545400u);
  q4=bat3_ema_update(q4,1);assert(bat3_ema_mv(q4)<54545400u);
  q4=bat3_ema_update(q4,54545400u);assert(bat3_ema_mv(q4)<54545400u);
  puts("PASS: Q4 EMA initial seed, rounding, 1 mV tracking, invalid input and numerical limits");
  printf("PASS: %u synthetic combinations; startup windows, direct conversion and percentages\n",n);
  return 0;
}
