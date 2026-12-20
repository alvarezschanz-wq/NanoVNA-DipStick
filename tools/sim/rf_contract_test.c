/* Native tests for target contracts; no hardware claims. */
#include <assert.h>
#include <stdio.h>
#include "../../vna_modules/rf_toolbox/rf_contract.h"
#include "../../NANOVNA_F/s21_math.h"
int main(void) {
  assert(rf_grid_valid(50000,1300000000,201,RF_F1_MIN_HZ,RF_F1_MAX_HZ,2,201));
  assert(!rf_grid_valid(49999,1300000000,201,RF_F1_MIN_HZ,RF_F1_MAX_HZ,2,201));
  assert(!rf_grid_valid(50000,50001,3,RF_F1_MIN_HZ,RF_F1_MAX_HZ,2,201));
  assert(!rf_grid_valid(50000,1300000001,201,RF_F1_MIN_HZ,RF_F1_MAX_HZ,2,201));
  assert(!rf_grid_valid(50000,1300000000,202,RF_F1_MIN_HZ,RF_F1_MAX_HZ,2,201));
  assert(!rf_grid_valid(50000,1300000000,1,RF_F1_MIN_HZ,RF_F1_MAX_HZ,2,201));
  assert(rf_grid_hz(50000,50005,3,1)==50002);
  assert(rf_grid_hz(50000,50005,3,2)==50005);
  assert(rf_grid_hz(50000,3000000000u,201,200)==3000000000u);
  assert(rf_uniform_step(50000,50005,3)==0);
  assert(rf_uniform_step(50000,50006,3)==3);
  assert(rf_uniform_step(50000,50000,201)==0);
  assert(rf_uniform_step(50000,50006,1)==0);
  assert(rf_fv3_effective_hz(54499,false)==50000);
  assert(rf_fv3_effective_hz(55000,false)==60000);
  assert(rf_fv3_effective_hz(55000,true)==55000);
  assert(rf_fv3_effective_hz(3000000000u,false)==3000000000u);
  assert(rf_fv3_uniform_step(50000,70000,3,false)==10000);
  assert(rf_fv3_uniform_step(50000,51000,3,false)==0);
  assert(rf_fv3_uniform_step(50000,75000,3,false)==0);
  assert(rf_fv3_uniform_step(50000,75000,3,true)==12500);
  assert(rf_complex_valid(0,0) && !rf_complex_valid(NAN,0) && !rf_complex_valid(0,INFINITY));
  const float v[2][2]={{0,0},{2,2}};
  float out[2]; const uint32_t edge=60000;
  assert(!rf_s21_interp(v,2,50000,70000,60000,out,&edge,1));
  assert(rf_s21_interp(v,2,50000,70000,60000,out,NULL,0) && out[0]==1);
  assert(rf_s21_interp(v,2,50000,70000,70000,out,&edge,1) && out[0]==2);
  assert(!s21_interp(v,2,269000000,271000000,270000000,out));
  assert(!s21_interp(v,2,539000000,541000000,540000000,out));
  assert(!s21_interp(v,2,809000000,811000000,810000000,out));
  assert(s21_interp(v,2,809000000,811000000,811000000,out) && out[0]==2);
  puts("PASS RF contract: bounds, inclusive grid, uniformity, V3 MAX/LMX, finite data, target interpolation edges");
}
