/* Tests of the actual CDC control and command code. Not a USB bus emulator. */
#include <stdio.h>
#include <assert.h>
#define USB_HOST_TEST
#include "../../NANOVNA_F/usb_cdc.c"
static float data[2][201][2];
static unsigned samples, fail_at, prepared;
static bool allow_cal;
bool pc_rf_prepare(uint32_t lo,uint32_t hi,unsigned n,bool corrected){(void)lo;(void)hi;(void)n;prepared++;return !corrected||allow_cal;}
bool pc_rf_sample(unsigned c,unsigned i,uint32_t f,bool corrected){
  (void)corrected;assert(c<2 && i<201 && f>=PC_MIN && f<=PC_MAX);
  if(++samples==fail_at)return false;
  data[c][i][0]=c?0.5f:0.125f;data[c][i][1]=c?-0.25f:0.0f;return true;
}
const float *pc_rf_value(unsigned c,unsigned i){return data[c][i];}
static void req(uint8_t type,uint8_t b,uint16_t v,uint16_t ix,uint16_t len) {
  uint8_t s[8]={type,b,v,v>>8,ix,ix>>8,len,len>>8};control_setup(s);
}
static void check_tx(unsigned ep,unsigned addr,const void *p,unsigned len) {
  uint8_t tmp[64];assert(BD(ep,2)==len);assert((EP(ep)&TX_MASK)==TX_VALID);
  pma_read(addr,tmp,len);assert(!memcmp(tmp,p,len));
}
static void complete(unsigned ep) {
  EP(ep)=(EP(ep)&~TX_MASK)|TX_NAK|CTR_TX;ep_ack(ep,CTR_TX);
  if(ep==0)ctrl_tx_done();else if(ep==1)tx_busy=0;
}
static void feed(const char *s,unsigned n) {
  assert(!rx_pending && n<=sizeof packet);memcpy(packet,s,n);rx_pending=1;rx_n=n;rx_pos=0;ep_stat(1,RX_MASK,RX_NAK);bulk_poll();
}
static void answer(const char *s) {
  while(*s){unsigned n=BD(1,2);assert(tx_busy && n && n<=strlen(s));check_tx(1,EP1_TX,s,n);s+=n;complete(1);bulk_poll();}
}
static void request(const char *s){feed(s,strlen(s));}
static void collect(char *out,size_t cap){size_t n=0;for(unsigned k=0;k<4000;k++){
  if(tx_busy){unsigned len=BD(1,2);assert(n+len<cap);pma_read(EP1_TX,(uint8_t*)out+n,len);n+=len;out[n]=0;complete(1);}
  bulk_poll();if(n>=4&&!memcmp(out+n-4,"ch> ",4)){assert(!pc.active&&!pc.stream);return;}
}assert(0 && "response timeout");}
int main(void) {
  const uint8_t *p;unsigned n;
  assert(descriptor(0x100,&p,&n)&&n==18&&p[0]==n&&p[7]==64);
  assert(descriptor(0x200,&p,&n)&&n==67&&p[2]==n);
  for(unsigned i=0;i<n;) {assert(p[i]>=2&&i+p[i]<=n);i+=p[i];}
  for(unsigned i=0;i<3;i++){assert(descriptor(0x300+i,&p,&n));assert(p[0]==n&&p[1]==3);}
  assert(!descriptor(0x600,&p,&n));
  puts("PASS descriptors and PMA layout");
  bus_reset();assert(DADDR==0x80 && !configured && BD(0,6)==0x8400);
  req(0x80,6,0x100,0,8);check_tx(0,EP0_TX,dev,8);complete(0);
  req(0x80,6,0x200,0,255);check_tx(0,EP0_TX,cfg,64);complete(0);check_tx(0,EP0_TX,cfg+64,3);complete(0);
  req(0,5,42,0,0);assert(DADDR==0x80);complete(0);assert(DADDR==0xaa);
  req(0,9,1,0,0);assert(!configured);complete(0);assert(configured==1 && (EP(1)&RX_MASK)==RX_VALID);
  req(0x21,0x20,0,0,7);assert(ctrl_out);
  uint8_t newcode[]={0x80,0x25,0,0,0,0,8};pma_write(EP0_RX,newcode,7);BD(0,6)=0x8407;ctrl_rx_done(CTR_RX);complete(0);
  req(0xa1,0x21,0,0,7);check_tx(0,EP0_TX,newcode,7);complete(0);
  req(0x21,0x22,3,0,0);complete(0);
  req(0x80,6,0x600,0,10);assert((EP(0)&TX_MASK)==TX_STALL);
  req(0x80,6,0x100,0,18);check_tx(0,EP0_TX,dev,18);complete(0);
  puts("PASS EP0 descriptors, multi-packet response, deferred address/config, CDC line coding, stall recovery");
  /* An idle poll must not rearm a packet just received by hardware. */
  ep_stat(1,RX_MASK,RX_NAK);bulk_poll();assert((EP(1)&RX_MASK)==RX_NAK);
  feed("",0);assert((EP(1)&RX_MASK)==RX_VALID);
  feed("pi",2);assert(!tx_busy);feed("ng\r",3);answer("pong\r\nch> ");
  feed("\nhelp\r\nversion\n",15);answer(PC_HELP "\r\nch> ");answer(PC_VERSION "\r\nch> ");
  feed("scan 1 2 101\r",13);answer("ERR: range or points (50000..1300000000 Hz, 2..201)\r\nch> ");
  char oversized[64];memset(oversized,'x',sizeof oversized);feed(oversized,sizeof oversized);feed("\r",1);answer("ERR: line too long\r\nch> ");
  feed("ping\r",5);answer("pong\r\nch> ");
  feed("pinx\bg\r",7);answer("pong\r\nch> ");
  feed("ping\rping\r",10);answer("pong\r\nch> ");answer("pong\r\nch> ");
  puts("PASS fragmented commands, CRLF, multiple commands per packet, overflow, backspace, rejection of invalid commands");
  feed("pi",2);bus_reset();assert(!configured&&!rx_pending&&!rx_n&&!line_n&&!reply&&!tx_busy);
  req(0,9,1,0,0);complete(0);feed("ping\r",5);answer("pong\r\nch> ");
  puts("PASS reset and reconfiguration discard partial command");
  char out[24000];
  request("data 0\r");collect(out,sizeof out);assert(strstr(out,"no complete scan"));
  request("scan 1000000 30000000 201\r");collect(out,sizeof out);assert(!strcmp(out,"ch> ")&&samples==402&&pc.valid);
  request("frequencies\r");collect(out,sizeof out);assert(!strncmp(out,"1000000\r\n",9)&&strstr(out,"30000000\r\nch> "));
  unsigned lines=0;for(char *p=out;*p;p++)lines+=*p=='\n';assert(lines==201);
  request("data 0\r");collect(out,sizeof out);lines=0;for(char *p=out;*p;p++)lines+=*p=='\n';assert(lines==201&&strstr(out,"1.250000e-01 0.000000e+00"));
  request("data 1\r");collect(out,sizeof out);assert(strstr(out,"5.000000e-01 -2.500000e-01"));
  request("scan 1 2 101\r");collect(out,sizeof out);assert(!pc.valid);
  request("scan 1000000 30000000 11 0b111\r");collect(out,sizeof out);assert(strstr(out,"1000000 1.250000e-01 0.000000e+00 5.000000e-01 -2.500000e-01"));
  request("scan 1000000 30000000 11 1\r");collect(out,sizeof out);assert(!pc.valid);
  request("cal on\r");collect(out,sizeof out);request("scan 1000000 30000000 11\r");collect(out,sizeof out);assert(strstr(out,"calibration unavailable")&&!pc.valid);
  allow_cal=true;request("scan 1000000 30000000 11\r");collect(out,sizeof out);assert(pc.valid);
  fail_at=samples+4;request("scan 1000000 30000000 11\r");collect(out,sizeof out);assert(strstr(out,"scan discarded")&&!pc.valid);
  request("data 1\r");collect(out,sizeof out);assert(strstr(out,"no complete scan"));
  request("cal off\r");collect(out,sizeof out);request("scan 1000000 30000000 11\r");assert(pc.active);bus_reset();assert(!pc.active&&!pc.valid&&!pc.calibrated);
  req(0,9,1,0,0);complete(0);request("ping\r");collect(out,sizeof out);assert(!strcmp(out,"pong\r\nch> "));
  puts("PASS 201-point streaming, both channels, scan masks, bounds, calibration rejection, failed scan and reset");
  /* Same software cleanup function called after physical detach in stop.
     Cover interrupted RF acquisition, partial output, partial command,
     and repeated sessions, with a fresh RAW state each time. */
  for(unsigned scenario=0;scenario<3;scenario++){
    request("cal on\r");collect(out,sizeof out);assert(pc.calibrated);
    if(scenario==0){request("scan 1000000 30000000 201 7\r");assert(pc.active);}
    if(scenario==1){request("scan 1000000 30000000 11 7\r");
      for(unsigned k=0;k<100&&!tx_busy;k++)bulk_poll();
      assert(tx_busy&&pc.stream&&pc.valid);}
    if(scenario==2){feed("sca",3);assert(line_n==3);}
    ctrl_out=1;ctrl_status=1;ctrl_left=12;ctrl_zlp=1;ctrl_ptr=dev;pending_cfg=1;
    unsigned prev_samples=samples;
    session_clear();
    assert(!configured&&!pc.active&&!pc.valid&&!pc.stream&&!pc.calibrated);
    assert(!rx_pending&&!rx_n&&!rx_pos&&!line_n&&!reply&&!reply_zlp&&!tx_busy);
    assert(!ctrl_out&&!ctrl_status&&!ctrl_left&&!ctrl_zlp&&!ctrl_ptr&&pending_cfg==0xff&&pending_addr==0xff);
    bulk_poll();assert(samples==prev_samples);
    bus_reset();req(0,9,1,0,0);complete(0);
    request("cal\r");collect(out,sizeof out);assert(!strcmp(out,"RAW (host calibration)\r\nch> "));
    request("ping\r");collect(out,sizeof out);assert(!strcmp(out,"pong\r\nch> "));
  }
  puts("PASS RC5 exit while scanning, streaming or receiving: all session state discarded; reentry RAW");
  puts("ALL USB LOGIC TESTS PASSED (not physical USB)");
}
