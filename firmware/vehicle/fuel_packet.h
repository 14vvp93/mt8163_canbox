#ifndef CB_FUEL_PACKET_H
#define CB_FUEL_PACKET_H
#include "engine.h"
#include "codec.h"
enum { CB_FUEL_TYPE=0x16, CB_FUEL_LEN=13 };
static inline void cb_fuel_packet(const cb_fuel_counter *f,cb_packet *p,uint8_t seq) {
 p->type=CB_FUEL_TYPE;p->seq=seq;p->len=CB_FUEL_LEN;
 p->payload[0]=f->seen?1:0;
 const uint32_t values[]={f->steps,f->gaps,f->tick};
 for(unsigned i=0;i<3;++i)
  for(unsigned j=0;j<4;++j) p->payload[1+4*i+j]=(uint8_t)(values[i]>>(8*j));
}
#endif
