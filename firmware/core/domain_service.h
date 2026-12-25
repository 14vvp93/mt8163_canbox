#ifndef CB_DOMAIN_SERVICE_H
#define CB_DOMAIN_SERVICE_H
#include "domain_packet.h"
#include "telemetry.h"
typedef struct { uint8_t previous[CB_DOMAIN_PACKET_COUNT][CB_DOMAIN_PACKET_MAX],seq,next,valid; uint32_t sent[CB_DOMAIN_PACKET_COUNT],last; bool attempted; } cb_domain_service;
static inline bool cb_domain_offer(cb_domain_service *s,const cb_vehicle *v,uint32_t now,bool ready,cb_packet_sink sink,void *ctx) {
 if(!ready||!sink||(s->attempted&&(uint32_t)(now-s->last)<50)) return false;
 for(unsigned n=0;n<CB_DOMAIN_PACKET_COUNT;++n) {
  unsigned i=(s->next+n)%CB_DOMAIN_PACKET_COUNT;
  cb_packet p={0};cb_domain_packet(v,i,&p,s->seq);
  if((s->valid&(1u<<i))&&!memcmp(s->previous[i],p.payload,p.len)&&(uint32_t)(now-s->sent[i])<500) continue;
  s->last=now;s->attempted=true;s->next=(uint8_t)((i+1)%CB_DOMAIN_PACKET_COUNT);
  if(!sink(ctx,&p)) return false;
  memcpy(s->previous[i],p.payload,p.len);s->sent[i]=now;s->valid|=(uint8_t)(1u<<i);++s->seq;return true;
 }
 return false;
}
#endif
