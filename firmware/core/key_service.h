#ifndef CB_KEY_SERVICE_H
#define CB_KEY_SERVICE_H
#include "keys.h"
#include "telemetry.h"
typedef struct {
 cb_keys input;
 cb_key_event pending;
 uint32_t last;
 uint8_t seq;
 bool dirty,attempted,loss;
} cb_key_service;
static inline void cb_key_service_event(cb_key_service *s,cb_key_event e) {
 if(e.lost){s->loss=true;s->dirty=true;s->pending=(cb_key_event){0};return;}
 if(!e.pressed&&!e.released) return;
 if(s->dirty) { s->loss=true;s->pending=(cb_key_event){0}; }
 else s->pending=e;
 s->dirty=true;
}
static inline void cb_key_service_sample(cb_key_service *s,cb_key key,uint32_t now) {
 cb_key_service_event(s,cb_keys_sample(&s->input,key,now));
}
static inline void cb_key_service_resync(cb_key_service *s) {
 s->pending=(cb_key_event){0};s->dirty=true;s->loss=true;s->attempted=false;
}
static inline bool cb_key_service_offer(cb_key_service *s,uint32_t now,bool ready,cb_packet_sink sink,void *ctx) {
 cb_key_service_event(s,cb_keys_expire(&s->input,now));
 if(!ready||!sink) { cb_key_service_resync(s);return false; }
 if(!s->dirty&&s->attempted&&(uint32_t)(now-s->last)<100) return false;
 cb_packet p={0};p.type=0x14;p.seq=s->seq;p.len=4;
 p.payload[0]=(uint8_t)s->input.stable;
 p.payload[1]=s->loss?0:(uint8_t)s->pending.released;
 p.payload[2]=s->loss?0:(uint8_t)s->pending.pressed;
 p.payload[3]=(uint8_t)((s->input.initialized?1:0)|(s->loss?2:0));
 if(!sink(ctx,&p)) return false;
 s->pending=(cb_key_event){0};s->dirty=false;s->loss=false;s->attempted=true;s->last=now;++s->seq;
 return true;
}
#endif
