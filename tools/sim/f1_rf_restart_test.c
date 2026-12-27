/* RC5: real Si5351 and AIC3204 register writers against a fake I2C bus.
 * Tests shadow-cache reset after reinitialization, not the analog hardware,
 * STM32 DMA registers, USB timing or the quality of RF samples. GPL-3.0+. */
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "f_shim.h"
#include "si5351_f.h"

static uint8_t si[256], codec[256][256], page;
static unsigned pll_resets, gain_writes;
extern int current_band, current_band_c0, current_band_c1;
extern int g_lgainOld, g_rgainOld;

void delay_ms(uint32_t ms) { (void)ms; }
int i2c_write_reg(uint8_t addr,uint8_t reg,uint8_t val) {
  if (addr==0x60) {
    si[reg]=val;
    if(reg==177)pll_resets++;
  } else {
    assert(addr==0x18);
    if(reg==0)page=val;
    else if(page==0&&reg==1&&val==1) { memset(codec,0,sizeof codec);page=0; }
    else {
      codec[page][reg]=val;
      if(page==1&&(reg==0x3b||reg==0x3c))gain_writes++;
    }
  }
  return 0;
}
int i2c_write_regs(uint8_t addr,uint8_t reg,uint8_t *dat,uint8_t cnt) {
  for(unsigned i=0;i<cnt;i++)i2c_write_reg(addr,reg+i,dat[i]);
  return 0;
}
int main(void) {
  const int hz[]={7000000,145000000,435000000,1250000000};
  const int lg[]={0,0,40,68},rg[]={10,10,47,75};
  for(unsigned i=0;i<sizeof hz/sizeof hz[0];i++){
    si5351_init();
    tlv320aic3204_init_slave();
    si5351_set_frequency_with_offset_expand(hz[i],5000,SI5351_CLK_DRIVE_STRENGTH_2MA);
    tlv320aic3204_set_gain(lg[i],rg[i]);
    assert(codec[1][0x3b]==lg[i]&&codec[1][0x3c]==rg[i]);
    unsigned prev=pll_resets;
    si5351_init();
    assert(current_band==-1&&current_band_c0==-1&&current_band_c1==-1);
    assert(pll_resets>prev);
    prev=pll_resets;
    tlv320aic3204_init_slave();
    assert(g_lgainOld==-1&&g_rgainOld==-1);
    assert(codec[1][0x3b]==0&&codec[1][0x3c]==0);
    unsigned gains=gain_writes;
    /* Same frequency/band/gain as before reset MUST reprogram the hardware. */
    si5351_set_frequency_with_offset_expand(hz[i],5000,SI5351_CLK_DRIVE_STRENGTH_2MA);
    tlv320aic3204_set_gain(lg[i],rg[i]);
    assert(pll_resets>prev&&gain_writes==gains+2&&(si[3]&3)==0);
    assert(codec[1][0x3b]==lg[i]&&codec[1][0x3c]==rg[i]&&page==0);
  }
  puts("PASS RC5 RF warm initialization: PLL and PGA shadows reprogrammed at the same HF/VHF/UHF frequency");
}
