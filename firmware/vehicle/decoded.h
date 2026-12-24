#ifndef CB_DECODED_H
#define CB_DECODED_H
#include "state.h"
#include "codec.h"
enum { CB_DECODED_TYPE=0x10, CB_DECODED_COUNT=3 };
/* Fixed schema: validity mask, then three signed little-endian 16-bit values. */
static inline void cb_decoded_packet(const cb_vehicle *v,cb_packet *p,uint8_t seq) {
 const cb_signal *s[CB_DECODED_COUNT]={&v->turns,&v->ignition,&v->coolant};
 p->type=CB_DECODED_TYPE;p->seq=seq;p->len=7;p->payload[0]=0;
 for(unsigned i=0;i<CB_DECODED_COUNT;++i) {
  uint16_t x=s[i]->valid?(uint16_t)s[i]->value:0;
  if(s[i]->valid) p->payload[0]|=(uint8_t)(1u<<i);
  p->payload[1+2*i]=(uint8_t)x;
  p->payload[2+2*i]=(uint8_t)(x>>8);
 }
}
#endif
