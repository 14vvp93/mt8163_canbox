#ifndef CB_FUEL_SERVICE_H
#define CB_FUEL_SERVICE_H
#include "fuel_packet.h"
#include "telemetry.h"
typedef struct { uint32_t last; uint8_t seq; bool attempted; } cb_fuel_service;
static inline bool cb_fuel_offer(cb_fuel_service *s,const cb_fuel_counter *f,uint32_t now,bool ready,cb_packet_sink sink,void *ctx) {
 if(!ready||!sink||(s->attempted&&(uint32_t)(now-s->last)<500)) return false;
 s->attempted=true;s->last=now;
 cb_packet p={0};cb_fuel_packet(f,&p,s->seq);
 if(!sink(ctx,&p)) return false;
 ++s->seq;return true;
}
#endif
