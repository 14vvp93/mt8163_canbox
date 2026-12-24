#ifndef CB_DECODED_SERVICE_H
#define CB_DECODED_SERVICE_H
#include "decoded.h"
#include "telemetry.h"
typedef struct { uint8_t previous[7],seq; uint32_t last,sent; bool attempted,valid; } cb_decoded_service;
static inline bool cb_decoded_offer(cb_decoded_service *s,const cb_vehicle *v,uint32_t now,bool ready,cb_packet_sink sink,void *ctx) {
 if(!ready || !sink || (s->attempted && (uint32_t)(now-s->last)<20)) return false;
 cb_packet p={0}; cb_decoded_packet(v,&p,s->seq);
 if(s->valid && !memcmp(s->previous,p.payload,7) && (uint32_t)(now-s->sent)<500) return false;
 s->last=now;s->attempted=true;
 if(!sink(ctx,&p)) return false;
 memcpy(s->previous,p.payload,7);s->sent=now;s->valid=true;++s->seq;
 return true;
}
#endif
