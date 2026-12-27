/* Experimental STM32F103 USB FS CDC ACM, polled, no IRQ/RTOS.
 * Only active in PC Link. RF commands delegated to the application; no Flash writes. GPL-3.0-or-later.
 * Register semantics: ST RM0008 USB FS device, ChibiOS USBv1 reference.
 */
#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include "usb_cdc.h"
#ifndef USB_HOST_TEST
#include "hw.h"
#define UREG(a) (*(volatile uint16_t *)(uintptr_t)(0x40005c00u+(a)))
#define PMA(a) (*(volatile uint16_t *)(uintptr_t)(0x40006000u+2u*(a)))
#else
/* Host tests exercise descriptors, parser and control requests, not bus timing. */
#include <assert.h>
static uint16_t regs[64], pma[256];
#define UREG(a) regs[(a)/4]
#define PMA(a) pma[(a)/2]
#endif
#define EP(n) UREG(4u*(n))
#define CNTR UREG(0x40)
#define ISTR UREG(0x44)
#define DADDR UREG(0x4c)
#define BTABLE UREG(0x50)
#define CTR_RX 0x8000u
#define CTR_TX 0x0080u
#define SETUP 0x0800u
#define RX_MASK 0x3000u
#define TX_MASK 0x0030u
#define RX_VALID 0x3000u
#define TX_VALID 0x0030u
#define RX_NAK 0x2000u
#define TX_NAK 0x0020u
#define RX_STALL 0x1000u
#define TX_STALL 0x0010u
#define EP_KEEP 0x070fu
#define RESET 0x0400u
#define EP0_TX 0x40u
#define EP0_RX 0x80u
#define EP1_TX 0xc0u
#define EP1_RX 0x100u
#define EP2_TX 0x140u
#define BD(ep,off) PMA((ep)*8u+(off))
_Static_assert(EP2_TX+8<=512,"PMA bounds");
/* Reuse the NanoVNA project's existing ST VCP identity for private tests.
 * A redistributable product needs an authorized VID/PID. */
static const uint8_t dev[]={18,1,0x00,0x02,2,0,0,64,0x83,0x04,0x40,0x57,0x01,0x03,1,2,0,1};
static const uint8_t cfg[]={9,2,67,0,2,1,0,0xc0,50,
  9,4,0,0,1,2,2,1,0, 5,0x24,0,0x10,1, 5,0x24,1,0,1,
  4,0x24,2,2, 5,0x24,6,0,1, 7,5,0x82,3,8,0,16,
  9,4,1,0,2,10,0,0,0, 7,5,1,2,64,0,0, 7,5,0x81,2,64,0,0};
static const uint8_t lang[]={4,3,9,4};
static const uint8_t maker[]={18,3,'D',0,'i',0,'p',0,'S',0,'t',0,'i',0,'c',0,'k',0};
static const uint8_t product[]={32,3,'D',0,'i',0,'p',0,'S',0,'t',0,'i',0,'c',0,'k',0,'-',0,'F',0,' ',0,'U',0,'S',0,'B',0,'1',0};
_Static_assert(sizeof cfg==67,"CDC config size");
_Static_assert(sizeof product==32,"product size");
static uint8_t coding[7], small[2];
static const uint8_t *ctrl_ptr;
static uint16_t ctrl_left;
static uint8_t ctrl_zlp, ctrl_out, ctrl_status, pending_addr, pending_cfg, configured;
static uint8_t packet[64], rx_n, rx_pos, rx_pending, tx_busy, swallow_lf, overflow, line_n;
static char line[48];
static const char *reply;
static uint8_t reply_zlp;
#ifndef USB_HOST_TEST
static uint8_t old_dp, old_dm;
#endif
/* STAT/DTOG are toggle-on-write; CTR flags are clear-on-zero. */
static void ep_write(unsigned ep,uint16_t v) {
#ifdef USB_HOST_TEST
  uint16_t r=EP(ep);
  EP(ep)=(v&EP_KEEP)|((r^v)&0x7070u)|(r&v&(CTR_RX|CTR_TX));
#else
  EP(ep)=v;
#endif
}
static void ep_stat(unsigned ep,uint16_t mask,uint16_t value) {
  uint16_t r=EP(ep); ep_write(ep,(r&EP_KEEP)|CTR_RX|CTR_TX|((r^value)&mask));
}
static void ep_ack(unsigned ep,uint16_t flag) {
  ep_write(ep,(EP(ep)&EP_KEEP)|((CTR_RX|CTR_TX)&~flag));
}
static void ep_init(unsigned ep,uint16_t type,uint16_t stat) {
  uint16_t r=EP(ep); ep_write(ep,type|ep|((r^stat)&(RX_MASK|TX_MASK|0x4040u)));
}
static void pma_write(unsigned addr,const uint8_t *p,unsigned n) {
  for(unsigned i=0;i<n;i+=2) { uint16_t w=p[i]; if(i+1<n) w|=(uint16_t)p[i+1]<<8; PMA(addr+i)=w; }
}
static void pma_read(unsigned addr,uint8_t *p,unsigned n) {
  for(unsigned i=0;i<n;i+=2) { uint16_t w=PMA(addr+i); p[i]=(uint8_t)w; if(i+1<n) p[i+1]=(uint8_t)(w>>8); }
}
static void ep_send(unsigned ep,unsigned addr,const uint8_t *p,unsigned n) {
  pma_write(addr,p,n); BD(ep,2)=n; ep_stat(ep,TX_MASK,TX_VALID);
}
#include "pc_protocol.h"
static void bulk_clear(void) { pc_reset(); rx_n=rx_pos=rx_pending=tx_busy=swallow_lf=overflow=line_n=reply_zlp=0; reply=0; }
static void control_clear(void) {
  ctrl_ptr=NULL;ctrl_left=ctrl_zlp=ctrl_out=ctrl_status=0;pending_addr=pending_cfg=0xff;
}
/* Only software state: safe after the USB peripheral clock is disabled. */
static void session_clear(void) { configured=0;bulk_clear();control_clear(); }
static void set_config(uint8_t value) {
  configured=value; bulk_clear();
  ep_init(1,0,value ? RX_VALID|TX_NAK : 0);
  ep_init(2,0x600,value ? TX_NAK : 0);
}
static void bus_reset(void) {
  BTABLE=0; DADDR=0x80;
  BD(0,0)=EP0_TX; BD(0,2)=0; BD(0,4)=EP0_RX; BD(0,6)=0x8400;
  BD(1,0)=EP1_TX; BD(1,2)=0; BD(1,4)=EP1_RX; BD(1,6)=0x8400;
  BD(2,0)=EP2_TX; BD(2,2)=0; BD(2,4)=0; BD(2,6)=0;
  for(unsigned i=3;i<8;i++) ep_init(i,0,0);
  ep_init(0,0x200,RX_VALID|TX_NAK); set_config(0);
  control_clear();
  const uint8_t def[]={0x00,0xc2,1,0,0,0,8}; memcpy(coding,def,7);
}
static void ctrl_next(void) {
  unsigned n=ctrl_left>64?64:ctrl_left;
  if(n) { ep_send(0,EP0_TX,ctrl_ptr,n); ctrl_ptr+=n; ctrl_left-=n; }
  else if(ctrl_zlp) { ctrl_zlp=0; ep_send(0,EP0_TX,0,0); }
}
static void ctrl_data(const uint8_t *p,unsigned n,unsigned asked) {
  ctrl_ptr=p; ctrl_left=n<asked?n:asked; ctrl_zlp=(n<asked && !(n%64));
  ctrl_next();
}
static void ctrl_ok(void) { ctrl_status=1; ep_send(0,EP0_TX,0,0); }
static void ctrl_stall(void) { ctrl_out=ctrl_status=ctrl_zlp=0; ctrl_left=0; ep_stat(0,TX_MASK,TX_STALL); ep_stat(0,RX_MASK,RX_STALL); }
static bool descriptor(unsigned v,const uint8_t **p,unsigned *n) {
  switch(v) {
  case 0x100:*p=dev;*n=sizeof dev;return true;
  case 0x200:*p=cfg;*n=sizeof cfg;return true;
  case 0x300:*p=lang;*n=sizeof lang;return true;
  case 0x301:*p=maker;*n=sizeof maker;return true;
  case 0x302:*p=product;*n=sizeof product;return true;
  default:return false;
  }
}
static void control_setup(const uint8_t *s) {
  unsigned v=s[2]|s[3]<<8, idx=s[4]|s[5]<<8, len=s[6]|s[7]<<8;
  ctrl_left=ctrl_zlp=ctrl_out=ctrl_status=0; pending_addr=pending_cfg=0xff;
  ep_stat(0,TX_MASK,TX_NAK); ep_stat(0,RX_MASK,RX_VALID);
  if(s[0]==0x80 && s[1]==6) {const uint8_t *p;unsigned n;if(descriptor(v,&p,&n)){ctrl_data(p,n,len);return;}}
  if(s[0]==0 && s[1]==5 && v<128 && !idx && !len) {pending_addr=v;ctrl_ok();return;}
  if(s[0]==0 && s[1]==9 && v<=1 && !idx && !len) {pending_cfg=v;ctrl_ok();return;}
  if(s[0]==0x80 && s[1]==8 && !v && !idx && len==1) {small[0]=configured;ctrl_data(small,1,len);return;}
  if(s[1]==0 && (s[0]==0x80 || s[0]==0x81 || s[0]==0x82) && !v && len==2) {
    if((s[0]==0x80 && !idx)||(s[0]==0x81 && idx<2)||(s[0]==0x82 && (idx==0 || idx==0x80 || idx==1 || idx==0x81 || idx==0x82))) {
      small[0]=s[0]==0x80?1:0;small[1]=0;ctrl_data(small,2,len);return;
    }
  }
  if(configured && s[0]==0x81 && s[1]==10 && !v && idx<2 && len==1) {small[0]=0;ctrl_data(small,1,len);return;}
  if(configured && s[0]==0x01 && s[1]==11 && !v && idx<2 && !len) {ctrl_ok();return;}
  if(configured && s[0]==0x21 && s[1]==0x20 && !v && !idx && len==7) {ctrl_out=1;return;}
  if(configured && s[0]==0xa1 && s[1]==0x21 && !v && !idx && len==7) {ctrl_data(coding,7,len);return;}
  if(configured && s[0]==0x21 && s[1]==0x22 && !idx && !len) {ctrl_ok();return;}
  ctrl_stall();
}
static void ctrl_tx_done(void) {
  if(ctrl_status) {
    ctrl_status=0;
    if(pending_addr!=0xff) {DADDR=0x80|pending_addr;pending_addr=0xff;}
    if(pending_cfg!=0xff) {set_config(pending_cfg);pending_cfg=0xff;}
  } else ctrl_next();
}
static void ctrl_rx_done(uint16_t r) {
  unsigned n=BD(0,6)&0x3ffu;
  if(r&SETUP) {
    uint8_t s[8]; if(r&CTR_TX) ep_ack(0,CTR_TX);
    if(n!=8) {ctrl_stall();return;}
    pma_read(EP0_RX,s,8);control_setup(s);
  } else if(ctrl_out) {
    if(n==7) {pma_read(EP0_RX,coding,7);ctrl_out=0;ctrl_ok();} else {ctrl_stall();return;}
  } else if(n!=0) {ctrl_stall();return;}
  else {ctrl_left=ctrl_zlp=0;}
  /* A rejected setup must leave STALL intact. */
  if((EP(0)&RX_MASK)!=RX_STALL) ep_stat(0,RX_MASK,RX_VALID);
}
static void byte_in(uint8_t c) {
  if(c=='\n' && swallow_lf){swallow_lf=0;return;}
  swallow_lf=0;
  if(c=='\r'||c=='\n') {
    line[line_n]=0; reply=overflow?"ERR: line too long\r\nch> ":pc_command(line);
    line_n=overflow=0;swallow_lf=c=='\r';
  } else if(c==8||c==127) {if(line_n && !overflow)line_n--;}
  else if(c>=32 && c<=126) {if(line_n<sizeof line-1)line[line_n++]=(char)c;else overflow=1;}
}
static void bulk_poll(void) {
  if(!configured || tx_busy)return;
  if(!reply && !reply_zlp && pc.active) { reply=pc_step(); if(pc.active)return; }
  if(!reply && !reply_zlp && pc.stream) reply=pc_next();
  if(!reply && !reply_zlp && rx_pending) {
    while(rx_pos<rx_n && !reply && !pc.active && !pc.stream)byte_in(packet[rx_pos++]);
    if(rx_pos==rx_n) {rx_pos=rx_n=rx_pending=0;ep_stat(1,RX_MASK,RX_VALID);}
  }
  if(reply) {
    unsigned n=0;while(n<64 && reply[n])n++;
    ep_send(1,EP1_TX,(const uint8_t *)reply,n);tx_busy=1;reply+=n;
    if(!*reply){reply=0;reply_zlp=n==64;}
  } else if(reply_zlp){ep_send(1,EP1_TX,0,0);tx_busy=1;reply_zlp=0;}
}
void f1_usb_poll(void) {
  uint16_t i=ISTR;
  if(i&RESET) {ISTR=(uint16_t)~RESET;bus_reset();}
  /* Do not enter low power: polling continues through suspend/resume. */
  ISTR=(uint16_t)~(i&0x7b00u); /* clear PMAOVR, ERR, WKUP, SUSP, SOF/ESOF below as applicable */
  for(unsigned tries=0;tries<16 && (ISTR&0x8000u);tries++) {
    unsigned ep=ISTR&15u;if(ep>=8)break;
    uint16_t r=EP(ep);
    if(ep==0 && (r&CTR_RX) && (r&SETUP)) {ep_ack(0,CTR_RX);ctrl_rx_done(r);continue;}
    if(r&CTR_TX) {ep_ack(ep,CTR_TX);if(ep==0)ctrl_tx_done();else if(ep==1)tx_busy=0;}
    if(r&CTR_RX) {
      ep_ack(ep,CTR_RX);
      if(ep==0)ctrl_rx_done(r);
      else if(ep==1 && configured) {
        unsigned n=BD(1,6)&0x3ffu;
        if(!rx_pending) {
          rx_pending=1;rx_pos=0;rx_n=0;
          if(n<=sizeof packet) {pma_read(EP1_RX,packet,n);rx_n=n;}
        }
        /* RX stays NAK until packet consumed. */
      }
    }
  }
  bulk_poll();
}
#ifndef USB_HOST_TEST
#define APB1ENR REG(0x4002101c)
#define APB1RSTR REG(0x40021010)
/* F v1 PCB rev 2.2: R14 (1.5k) connects USB_DP to PC10, NOT VDD.
 * Stock Src/main.c MY_USBDP_IO_Init drives PC10 high to attach.
 * Keep the bus detached until USB registers and EP0 are ready.
 * PC10 is dedicated to USB attach on this board; leave it low outside PC Link.
 */
void f1_usb_start(void) {
  old_dp=(G_CRH(GPIOA)>>16)&15u;old_dm=(G_CRH(GPIOA)>>12)&15u;
  PIN_LO(GPIOC,10);pin_mode(GPIOC,10,PM_OUT50);
  delay_ms(100);
  pin_mode(GPIOA,11,PM_IN);pin_mode(GPIOA,12,PM_IN);
  APB1ENR|=1u<<23; APB1RSTR|=1u<<23; APB1RSTR&=~(1u<<23);
  CNTR=3;CNTR=1;delay_ms(2);CNTR=0;ISTR=0;bus_reset();
  PIN_HI(GPIOC,10);
}
void f1_usb_stop(void) {
  PIN_LO(GPIOC,10);delay_ms(30);
  CNTR=3;ISTR=0;APB1ENR&=~(1u<<23);
  pin_mode(GPIOA,11,old_dm);pin_mode(GPIOA,12,old_dp);
  session_clear(); /* discard pending command, scan, stream and correction mode */
}
#endif
