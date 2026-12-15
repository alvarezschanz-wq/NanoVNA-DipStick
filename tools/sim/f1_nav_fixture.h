/* Navigation-only fixture. Real storage is covered separately by s21_f1_test.
 * No MCU registers, no Flash writes. The actual dt_ui.c is compiled below. */
#include "rf.h"
#include "../../NANOVNA_F/usb_cdc.h"
#include "../../NANOVNA_F/s21_math.h"
#define NSAMP_SWEEP 96u
#define NSAMP_CAL 384u
#define S21_SLOT_BYTES 8192u
#define SLOT_ADDR(i) ((uintptr_t)&slots[(i)])
#define S21_ISO 4
#define S21_TRACK 3
#define S21_MAGIC 0x31325346u
typedef struct { uint32_t magic,lo,hi,points,sum; } s21_meta_t;
static const s21_meta_t *s21_get(int slot) { (void)slot;return NULL; }
static int s21_write_slot(int slot,const s21_meta_t *m,const float tr[][2],const float iso[][2]) { (void)slot;(void)m;(void)tr;(void)iso;abort(); }
static void input_poll(void) { }
static uint32_t nav_rf_hz;
void rf_set_freq(uint32_t hz) {nav_rf_hz=hz;}
int rf_measure_s21(cf_t *g,uint32_t n) { (void)n; float x=((float)nav_rf_hz-15500000.0f)/4000000.0f;g->re=1.0f/(1+x*x);g->im=0;return 1; }
