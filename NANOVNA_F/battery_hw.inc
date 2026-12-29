/* Included only in F1 BAT3 hw.c. ADC2 PC0 and ADC1 VREFINT.
 * F1 RF sampling uses I2S; do not use this driver on F V2/V3. */
#include "../NANOVNA_F/battery_f1.h"
#define B3_ADC1 0x40012400u
#define B3_ADC2 0x40012800u
#define B3_SR(a) REG((a)+0x00u)
#define B3_CR1(a) REG((a)+0x04u)
#define B3_CR2(a) REG((a)+0x08u)
#define B3_SMPR1(a) REG((a)+0x0Cu)
#define B3_SQR1(a) REG((a)+0x2Cu)
#define B3_SQR3(a) REG((a)+0x34u)
#define B3_DR(a) REG((a)+0x4Cu)
static bat3_info_t b3;
static uint32_t b3_last;
static uint32_t b3_ema_q4; /* BAT4: one state, owned by the measurement driver */
static int b3_ready;

static int b3_init_adc(uint32_t a, unsigned ch) {
  B3_CR1(a)=0; B3_CR2(a)=0; delay_ms(1);
  B3_SMPR1(a)=7u<<((ch-10u)*3u); /* longest sample, 239.5 cycles */
  B3_SQR1(a)=0; B3_SQR3(a)=ch;
  B3_CR2(a)=(7u<<17)|(1u<<20)|1u|(ch==17u?(1u<<23):0u);
  delay_ms(2);
  B3_CR2(a)|=1u<<3;
  if (!wait_set(&B3_CR2(a),1u<<3,0,200000)) return 0;
  B3_CR2(a)|=1u<<2;
  return wait_set(&B3_CR2(a),1u<<2,0,200000);
}

static int b3_adc_read(uint32_t a) {
  B3_SR(a)=0; B3_CR2(a)|=1u<<22;
  if (!wait_set(&B3_SR(a),2,2,200000)) return -1;
  return (int)(B3_DR(a)&0xfffu);
}

/* Ordinary reading: just the mean of 16 paired conversions.
 * No spread check, rejection window, sorting or classifier. */
static int b3_sample(void) {
  b3.mv=b3.adc=b3.ref=b3.pin=b3.vdda=0;
  if (!b3_ready) return 0;
  unsigned as=0, rs=0;
  for (unsigned i=0;i<BAT3_N;i++) {
    int ref=b3_adc_read(B3_ADC1);
    if (ref<0) return 0;
    int adc=b3_adc_read(B3_ADC2);
    if (adc<0) return 0;
    rs+=(unsigned)ref; as+=(unsigned)adc;
  }
  return bat3_decode(&b3,as,rs);
}

/* Boot only: use two independent averages in the same voltage band.
 * A weak PA15 probe is allowed only if BOTH valid readings are below
 * the x11.1 band. No probing on ADC failure or ambiguous middle levels. */
static unsigned b3_probe(int *low) {
  *low=0;
  if (!b3_sample()) return BAT3_UNKNOWN;
  unsigned first=b3.pin;
  delay_ms(20);
  if (!b3_sample()) return BAT3_UNKNOWN;
  *low=first<244u && b3.pin<244u;
  unsigned p=bat3_profile(first);
  return p==bat3_profile(b3.pin)?p:BAT3_UNKNOWN;
}

void bat_init(void) {
  RCC_APB2ENR|=(1u<<9)|(1u<<10);
  pin_mode(GPIOC,0,PM_ANALOG);
  b3_ready=b3_init_adc(B3_ADC1,17)&&b3_init_adc(B3_ADC2,10);
  b3.profile=BAT3_UNKNOWN; b3.pa15=BAT3_KEEP;
  b3_ema_q4=0;
  int low;
  b3.profile=b3_probe(&low);
  if (!b3.profile && low) {
    unsigned oldmode=(G_CRH(GPIOA)>>28)&15u;
    unsigned oldout=(G_ODR(GPIOA)>>15)&1u;
    /* Only a weak pull-up, never drive an unidentified pin push-pull. */
    pin_mode(GPIOA,15,PM_IN);
    PIN_HI(GPIOA,15);
    pin_mode(GPIOA,15,PM_IN_PUD);
    delay_ms(20);
    if (b3_probe(&low)==BAT3_ELEVENTH) {
      b3.profile=BAT3_ELEVENTH;
      b3.pa15=BAT3_PULLUP;
    } else {
      pin_mode(GPIOA,15,PM_IN);
      PIN_SET(GPIOA,15,oldout);
      pin_mode(GPIOA,15,oldmode);
      b3.pa15=BAT3_RESTORED;
      (void)b3_sample(); /* diagnostics in the restored pin configuration */
    }
  }
  b3.mv=bat3_voltage(b3.pin,b3.profile);
  b3_ema_q4=bat3_ema_update(b3_ema_q4,b3.mv);
  b3_last=now_ms();
}

/* Cache even an unavailable result so UI redraws never hammer the ADC.
 * Profile and PA15 are read-only from here until the next power-up. */
int bat3_read_mv(void) {
  uint32_t now=now_ms();
  if (now-b3_last>=BAT3_INTERVAL_MS) {
    if (b3_sample()) b3.mv=bat3_voltage(b3.pin,b3.profile);
    b3_ema_q4=bat3_ema_update(b3_ema_q4,b3.mv); /* exactly once per valid batch */
    b3_last=now;
  }
  /* BAT3 failure semantics unchanged. About retains the unfiltered VBAT. */
  return b3.mv?(int)bat3_ema_mv(b3_ema_q4):0;
}

const bat3_info_t *bat3_info(void) { return &b3; }
