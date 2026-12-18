/* Register mock exercises the included F1 driver. NOT a physical ADC model.
 * GPL-3.0-or-later. */
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#define GPIOA 0x40010800u
#define GPIOC 0x40011000u
#define PM_ANALOG 0u
#define PM_IN 4u
#define PM_IN_PUD 8u
static volatile uint32_t regs[0x3000/4];
#define REG(a) regs[((a)-0x40010000u)/4u]
#define G_CRH(p) REG((p)+4u)
#define G_ODR(p) REG((p)+12u)
#define RCC_APB2ENR apb2
#define PIN_HI(p,n) (G_ODR(p)|=1u<<(n))
#define PIN_SET(p,n,v) ((v)?PIN_HI(p,n):(G_ODR(p)&=~(1u<<(n))))
static volatile uint32_t apb2;
static unsigned pin_mv, enabled_mv, supply_mv, pin_changes, conversions, ref_conversions;
static unsigned adc_noise, ref_noise, alternate_pin, zero_ref, adc_timeout, ref_timeout, cal_timeout;
static uint32_t mock_now;
static uint32_t now_ms(void) {return mock_now;}
static void delay_ms(unsigned ms) {mock_now+=ms;}
static void pin_mode(uint32_t p,int n,unsigned mode) {
  volatile uint32_t *r=&REG(p+(n>=8?4u:0u));unsigned sh=(n&7)*4u;
  *r=(*r&~(15u<<sh))|(mode<<sh);
  if (p==GPIOA && n==15) {
    assert(mode==PM_IN || mode==PM_IN_PUD || mode==PM_ANALOG); /* test fixture: no strong drive */
    pin_changes++;
  }
}
static int wait_set(volatile uint32_t *r,uint32_t mask,uint32_t want,uint32_t tries) {
  (void)tries;
  if (mask==2 && want==2) {
    unsigned mv;
    if (r==&REG(0x40012800u)) {
      if (adc_timeout) return 0;
      unsigned enabled=(G_ODR(GPIOA)&(1u<<15)) && ((G_CRH(GPIOA)>>28)==PM_IN_PUD);
      mv=enabled?enabled_mv:pin_mv;
      if (alternate_pin && (conversions/16u)%2u) mv=alternate_pin;
      if (adc_noise) mv=(conversions%2u)?mv+adc_noise:mv-adc_noise;
      conversions++;
      REG(0x4001284cu)=(mv*4095u+supply_mv/2u)/supply_mv;
    } else {
      if (ref_timeout) return 0;
      mv=zero_ref?0:1200;
      if (ref_noise) mv=(ref_conversions%2u)?mv+ref_noise:mv-ref_noise;
      ref_conversions++;
      REG(0x4001244cu)=(mv*4095u+supply_mv/2u)/supply_mv;
    }
  } else if (cal_timeout) return 0;
  *r=(*r&~mask)|want;
  return 1;
}
#include "../../NANOVNA_F/battery_hw.inc"

static void reset(unsigned idle,unsigned enabled) {
  memset((void*)regs,0,sizeof regs); memset(&b3,0,sizeof b3);
  mock_now=apb2=pin_changes=conversions=ref_conversions=0;
  adc_noise=ref_noise=alternate_pin=zero_ref=adc_timeout=ref_timeout=cal_timeout=0;
  pin_mv=idle;enabled_mv=enabled;supply_mv=3300;
  G_CRH(GPIOA)=PM_IN<<28;G_ODR(GPIOA)=0;
}
static int poll(void) {mock_now+=BAT3_INTERVAL_MS;return bat3_read_mv();}
static int poll_raw(void) {(void)poll();return (int)b3.mv;}
static void near(int actual,int expected) {assert(actual>=expected-15 && actual<=expected+15);}
int main(void) {
  reset(2100,0);bat_init();assert(b3.profile==BAT3_HALF && !pin_changes);
  near(bat3_read_mv(),4200);assert(conversions==32 && ref_conversions==32);
  assert(B3_SQR3(B3_ADC1)==17 && B3_SQR3(B3_ADC2)==10 && B3_CR2(B3_ADC1)&(1u<<23));
  assert((apb2&((1u<<9)|(1u<<10)))==((1u<<9)|(1u<<10)));
  /* USB -> battery: large scatter on both channels, lower VDDA, no rejection
     on the input. Verify raw ADC conversion independently of the EMA. */
  supply_mv=3100;pin_mv=2045;adc_noise=90;ref_noise=80;
  for (int i=0;i<100;i++) {
    near(poll_raw(),4090); assert(b3.profile==BAT3_HALF && !pin_changes);
    unsigned reads=conversions;
    (void)bat3_read_mv(); (void)bat3_read_mv(); assert(conversions==reads);
  }
  adc_noise=ref_noise=0;pin_mv=1300;
  near(poll_raw(),2600);assert(b3.profile==BAT3_HALF && !pin_changes); /* outside startup range */
  pin_mv=355;near(poll_raw(),710);assert(b3.profile==BAT3_HALF && !pin_changes); /* never reclassify */
  /* A real conversion failure produces N/A; zero result is also cached;
     the very next successful batch uses the same factor. */
  adc_timeout=1;assert(!poll() && b3.profile==BAT3_HALF);
  unsigned before=ref_conversions;
  assert(!bat3_read_mv() && ref_conversions==before);
  adc_timeout=0;pin_mv=2045;near(poll_raw(),4090);
  zero_ref=1;assert(!poll() && !b3.vdda && b3.profile==BAT3_HALF);
  zero_ref=0;near(poll_raw(),4090);
  ref_timeout=1;assert(!poll());ref_timeout=0;near(poll_raw(),4090);
  mock_now=UINT32_MAX-500u;b3_last=mock_now;
  mock_now+=BAT3_INTERVAL_MS-1;before=conversions;(void)bat3_read_mv();assert(conversions==before);
  mock_now++;(void)bat3_read_mv();assert(conversions==before+16u);
  /* Already enabled x11.1, and switched x11.1. */
  reset(356,0);bat_init();assert(b3.profile==BAT3_ELEVENTH&&b3.pa15==BAT3_KEEP&&!pin_changes);near(poll_raw(),3952);
  reset(0,356);bat_init();assert(b3.profile==BAT3_ELEVENTH&&b3.pa15==BAT3_PULLUP&&pin_changes==2);
  near(poll_raw(),3952);before=pin_changes;
  enabled_mv=420;near(poll_raw(),4662);assert(b3.profile==BAT3_ELEVENTH&&pin_changes==before);
  /* Weak pull-up insufficient: restore original latch + mode and stop probing. */
  reset(20,20);G_CRH(GPIOA)=PM_ANALOG<<28;G_ODR(GPIOA)=1u<<15;bat_init();
  assert(b3.profile==BAT3_UNKNOWN&&b3.pa15==BAT3_RESTORED&&G_CRH(GPIOA)==PM_ANALOG<<28&&G_ODR(GPIOA)==1u<<15);
  before=pin_changes;pin_mv=1975;assert(!poll()&&b3.profile==BAT3_UNKNOWN&&pin_changes==before&&b3.pin>=1974);
  reset(900,356);bat_init();assert(!b3.profile&&!pin_changes);assert(!poll());
  reset(1975,0);alternate_pin=356;bat_init();assert(!b3.profile&&!pin_changes);
  reset(0,356);cal_timeout=1;bat_init();assert(!b3_ready&&!pin_changes&&!poll());
  reset(0,356);adc_timeout=1;bat_init();assert(!b3.profile&&!pin_changes&&!poll());
  reset(0,356);zero_ref=1;bat_init();assert(!b3.profile&&!pin_changes&&!poll());
  /* Noise at the block-averaged input (the 83–86% reported on BAT3).
   * Calls between polls simulate redraws; assert cache/state are unchanged. */
  reset(2022,0);bat_init();
  assert(bat3_read_mv()==(int)b3.mv);
  unsigned min=UINT32_MAX,max=0,raw_min=UINT32_MAX,raw_max=0;
  uint32_t rng=123u;
  int last_percent=bat3_percent((unsigned)bat3_read_mv()), changes=0, raw_changes=0;
  int last_raw_percent=bat3_percent(b3.mv);
  for (int i=0;i<120;i++) {
    rng=rng*1664525u+1013904223u;
    pin_mv=2015u+((rng>>16)%16u);
    unsigned v=(unsigned)poll(), raw=b3.mv;
    if (i>=16) {
      if(v<min)min=v;
      if(v>max)max=v;
      if(raw<raw_min)raw_min=raw;
      if(raw>raw_max)raw_max=raw;
      changes+=bat3_percent(v)!=last_percent;
      raw_changes+=bat3_percent(raw)!=last_raw_percent;
    }
    last_percent=bat3_percent(v);last_raw_percent=bat3_percent(raw);
    uint32_t fixed=b3_ema_q4;unsigned count=conversions;
    for(int j=0;j<25;j++) assert(bat3_read_mv()==(int)v);
    assert(b3_ema_q4==fixed&&conversions==count&&b3.profile==BAT3_HALF&&!pin_changes);
  }
  assert(raw_max-raw_min>=25 && max-min<=15 && changes<raw_changes);
  printf("PASS: simulated batch jitter raw %u mV p-p, filtered %u mV p-p; percentage changes %d -> %d\n",
         raw_max-raw_min,max-min,raw_changes,changes);
  /* Real USB -> battery-like step, then recovery; filter state is never
   * reseeded by a read, GPIO state, or a single failed conversion. */
  reset(2100,0);bat_init();
  unsigned start=(unsigned)bat3_read_mv();pin_mv=2015;
  unsigned first=(unsigned)poll();
  assert(first<start && first>b3.mv && first>=start-24);
  unsigned prev=first;
  for(int i=0;i<38;i++){unsigned v=(unsigned)poll();assert(v<=prev&&v>=b3.mv);prev=v;}
  assert(prev<=b3.mv+2);
  uint32_t fixed=b3_ema_q4;
  adc_timeout=1;assert(!poll()&&b3_ema_q4==fixed);
  for(int i=0;i<25;i++)assert(!bat3_read_mv()&&b3_ema_q4==fixed);
  adc_timeout=0;pin_mv=2030;
  unsigned recovered=(unsigned)poll();
  assert(recovered>(fixed+8u)/16u&&recovered<b3.mv);
  for(int i=0;i<45;i++)(void)poll();
  assert((unsigned)bat3_read_mv()==b3.mv);
  /* Reboot with a new valid battery reading seeds it exactly. */
  reset(2100,0);bat_init();assert(bat3_read_mv()==(int)b3.mv);
  puts("PASS: EMA step response, cache across redraws, true ADC fault and recovery, restart seed");
  puts("PASS: register mock — one-time probe, both profiles, USB/battery noise, no reclassification, cache, timeouts, recovery and PA15 restore");
  return 0;
}
