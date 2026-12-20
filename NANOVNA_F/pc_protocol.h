/* PC Link command layer, included by usb_cdc.c. GPL-3.0-or-later.
 * No Flash writes, allocation, or UI changes. One RF point per USB poll. */
#include <math.h>
#include "../vna_modules/rf_toolbox/rf_contract.h"
#ifdef DT_FV2D_TOOLBOX
#define PC_MIN RF_FV2_MIN_HZ
#define PC_MAX RF_FV2_MAX_HZ
#define PC_RANGE_TEXT "50000..3000000000 Hz, 2..201"
#define PC_INFO "NanoVNA-F V2 Rev.D\r\nDipStick RF Toolbox V0.4-MP3D\r\n50 kHz - 3000 MHz; 201 points; S11 S21"
#else
#define PC_MIN RF_F1_MIN_HZ
#define PC_MAX RF_F1_MAX_HZ
#define PC_RANGE_TEXT RF_F1_PC_RANGE_TEXT
#define PC_INFO "NanoVNA-F\r\nDipStick-F V0.3-USB-alpha2\r\n" RF_F1_PC_INFO_TEXT
#endif
#define PC_NMAX RF_F1_PC_MAX_POINTS
#define PC_VERSION "0.3.0"
#define PC_HELP "help version info ping sweep scan frequencies data pause resume cal"
static struct {
  uint32_t lo, hi;
  unsigned n, index, channel, row;
  uint8_t active, valid, calibrated, stream, scan_mask;
} pc;
static char pc_line[96];
/* Implemented in dipstick.c (or test harness). */
extern bool pc_rf_prepare(uint32_t lo,uint32_t hi,unsigned n,bool corrected);
extern bool pc_rf_sample(unsigned channel,unsigned i,uint32_t f,bool corrected);
extern const float *pc_rf_value(unsigned channel,unsigned i);
static void pc_reset(void) {
  memset(&pc,0,sizeof pc);pc.lo=1000000;pc.hi=30000000;pc.n=101;
}
static uint32_t pc_freq(unsigned i) {return rf_grid_hz(pc.lo,pc.hi,pc.n,i);}
static bool pc_number(const char **s,uint32_t *v) {
  const char *p=*s;while(*p==' ')p++;
  unsigned base=10;if(p[0]=='0' && (p[1]=='b'||p[1]=='B')){base=2;p+=2;}
  uint32_t x=0;unsigned n=0;
  while(*p>='0' && *p<='9') {unsigned d=*p++-'0';if(d>=base || x>(UINT32_MAX-d)/base)return false;x=x*base+d;n++;}
  if(!n || (*p && *p!=' '))return false;
  while(*p==' ')p++;
  *v=x;*s=p;return true;
}
static char *pc_uint(char *p,uint32_t x) {
  char tmp[10];unsigned n=0;do{tmp[n++]=(char)('0'+x%10);x/=10;}while(x);
  while(n)*p++=tmp[--n];
  return p;
}
/* Scientific ASCII, seven significant digits, no printf-float/newlib heap. */
static char *pc_float(char *p,float v) {
  if(v<0){*p++='-';v=-v;}
  int e=0;if(v>0){while(v>=10){v*=0.1f;e++;}while(v<1){v*=10;e--;}}
  uint32_t m=(uint32_t)(v*1000000.0f+0.5f);
  if(m>=10000000){m=1000000;e++;}
  *p++=(char)('0'+m/1000000);*p++='.';m%=1000000;
  for(uint32_t d=100000;d;d/=10){*p++=(char)('0'+m/d);m%=d;}
  *p++='e';*p++=e<0?'-':'+';unsigned a=e<0?-e:e;*p++=(char)('0'+a/10);*p++=(char)('0'+a%10);return p;
}
static void pc_eol(char *p){*p++='\r';*p++='\n';*p=0;}
static void pc_stream(unsigned mask){pc.stream=mask;pc.row=0;}
/* Called only after prior response chunk has been accepted by USB. */
static const char *pc_next(void){
  if(!pc.stream)return NULL;
  if(pc.row==pc.n){pc.stream=0;return "ch> ";}
  char *p=pc_line;unsigned i=pc.row++;
  if(pc.stream&1)p=pc_uint(p,pc_freq(i));
  for(unsigned c=0;c<2;c++)if(pc.stream&(2u<<c)){
    const float *z=pc_rf_value(c,i);
    if(p!=pc_line)*p++=' ';
    p=pc_float(p,z[0]);*p++=' ';p=pc_float(p,z[1]);
  }
  pc_eol(p);return pc_line;
}
static const char *pc_start(uint32_t lo,uint32_t hi,uint32_t n,unsigned mask){
  if(!rf_grid_valid(lo,hi,n,PC_MIN,PC_MAX,RF_F1_PC_MIN_POINTS,PC_NMAX)||mask>7)
    return "ERR: range or points (" PC_RANGE_TEXT ")\r\nch> ";
  pc.valid=0;pc.lo=lo;pc.hi=hi;pc.n=n;
  if(mask==1){pc_stream(mask);return pc_next();}
  if(!pc_rf_prepare(lo,hi,n,pc.calibrated))return "ERR: calibration unavailable for range; use cal off or calibrate\r\nch> ";
  pc.active=1;pc.index=pc.channel=0;pc.scan_mask=mask;return NULL;
}
static const char *pc_step(void){
  if(!pc.active)return NULL;
  if(!pc_rf_sample(pc.channel,pc.index,pc_freq(pc.index),pc.calibrated)){
    pc.active=pc.valid=0;return "ERR: RF or calibration error; scan discarded\r\nch> ";
  }
  if(++pc.index==pc.n){pc.index=0;if(++pc.channel==2){pc.active=0;pc.valid=1;
    if(pc.scan_mask){pc_stream(pc.scan_mask);return pc_next();}return "ch> ";}}
  return NULL;
}
static const char *pc_command(const char *s){
  if(!*s)return "ch> ";
  if(!strcmp(s,"help"))return PC_HELP "\r\nch> ";
  if(!strcmp(s,"version"))return PC_VERSION "\r\nch> ";
  if(!strcmp(s,"info"))return PC_INFO "\r\nch> ";
  if(!strcmp(s,"ping"))return "pong\r\nch> ";
  if(!strcmp(s,"pause")||!strcmp(s,"resume"))return "ch> "; /* on-demand, no background RF */
  if(!strcmp(s,"cal"))return pc.calibrated?"Device correction ON (S11 active, S21 selected slot)\r\nch> ":"RAW (host calibration)\r\nch> ";
  if(!strcmp(s,"cal off")||!strcmp(s,"cal on")){pc.calibrated=s[4]=='o'&&s[5]=='n';pc.valid=0;return "ch> ";}
  if(!strcmp(s,"frequencies")){pc_stream(1);return pc_next();}
  if(!strcmp(s,"data 0")||!strcmp(s,"data 1")){
    if(!pc.valid)return "ERR: no complete scan\r\nch> ";
    pc_stream(s[5]=='0'?2:4);return pc_next();
  }
  if(!strcmp(s,"sweep")){
    char *p=pc_uint(pc_line,pc.lo);*p++=' ';p=pc_uint(p,pc.hi);*p++=' ';p=pc_uint(p,pc.n);
    memcpy(p,"\r\nch> ",7);return pc_line;
  }
  bool scan=!strncmp(s,"scan ",5),sweep=!strncmp(s,"sweep ",6);
  if(scan||sweep){pc.valid=0;const char *p=s+(scan?5:6);uint32_t lo,hi,n=pc.n,mask=0;
    if(pc_number(&p,&lo)&&pc_number(&p,&hi)&&(!*p||pc_number(&p,&n))&&(!*p||(scan&&pc_number(&p,&mask)))&&!*p)
      return pc_start(lo,hi,n,mask);
    return "ERR: scan start stop [points] [mask]\r\nch> ";
  }
  return "ERR: unsupported command\r\nch> ";
}
