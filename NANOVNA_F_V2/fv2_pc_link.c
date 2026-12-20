/* Exclusive USB session for F2 Rev.D; common PC Link protocol. GPL-3.0-or-later. */
#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include "usb_fv2.h"
#include "../NANOVNA_F/pc_protocol.h"
static char line[48];
static unsigned line_n;
static bool swallow_lf, overflow;
static const char *reply;
static uint32_t session;
static void reset_parser(void) {
  pc_reset(); line_n=0; swallow_lf=overflow=false; reply=NULL;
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

void fv2_pc_start(void) {
  reset_parser(); usb_start(); session=usb_session_id();
}
void fv2_pc_stop(void) {
  usb_stop(); reset_parser();
}
void fv2_pc_poll(void) {
  usb_poll();
  uint32_t now=usb_session_id();
  if(now!=session){reset_parser();session=now;}
  if(!usb_connected())return;
  if(reply){
    if(usb_try_write(reply,(unsigned)strlen(reply),session))reply=NULL;
    return;
  }
  if(pc.active){reply=pc_step();return;}
  if(pc.stream){reply=pc_next();return;}
  for(unsigned k=0;k<64 && !reply && !pc.active && !pc.stream;k++){
    int c=usb_read();
    if(c<0 || usb_session_id()!=session)break;
    byte_in((uint8_t)c);
  }
}
