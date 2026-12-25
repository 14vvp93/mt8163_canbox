#ifndef CB_VEHICLE_STATE_H
#define CB_VEHICLE_STATE_H
#include "can.h"
#include "engine.h"
#include "body.h"
#include "trip.h"
#include "climate.h"
typedef struct { int16_t value; uint32_t updated; bool valid; } cb_signal;
typedef struct {
 cb_signal turns, ignition, coolant;
 cb_motion_candidate motion;
 cb_body_candidate body;
 cb_trip_candidate trip;
 cb_climate_candidate climate;
 uint32_t domain_tick[5];
 uint8_t domain_valid, belts;
} cb_vehicle;
enum { CB_DOMAIN_MOTION=0, CB_DOMAIN_BODY, CB_DOMAIN_TRIP, CB_DOMAIN_CLIMATE, CB_DOMAIN_BELTS };
static inline void cb_domain_mark(cb_vehicle *s,unsigned i,uint32_t now) {
 s->domain_tick[i]=now;s->domain_valid|=(uint8_t)(1u<<i);
}
static inline void cb_domains_expire(cb_vehicle *s,uint32_t now,uint32_t ttl) {
 for(unsigned i=0;i<5;++i)
  if((uint32_t)(now-s->domain_tick[i])>=ttl) s->domain_valid&=(uint8_t)~(1u<<i);
}
static inline void cb_signal_set(cb_signal *s,int16_t v,uint32_t now) {
    s->value=v; s->updated=now; s->valid=true;
}
static inline bool cb_signal_fresh(const cb_signal *s,uint32_t now,uint32_t ttl) {
    return s->valid && (uint32_t)(now-s->updated)<ttl;
}
static inline void cb_signal_expire(cb_signal *s,uint32_t now,uint32_t ttl) {
    if(!cb_signal_fresh(s,now,ttl)) s->valid=false;
}
static inline bool cb_vehicle_decode(cb_vehicle *s,const cb_can_frame *f,uint32_t now) {
    if(f->extended || f->remote || f->len<1 || f->len>8) return false;
    uint8_t v=f->data[0];
    switch(f->id) {
    case 0x201:
        if(!cb_motion_decode(f,&s->motion)) return false;
        cb_domain_mark(s,CB_DOMAIN_MOTION,now);return true;
    case 0x433:
        if(!cb_body_decode(f,&s->body)) return false;
        cb_domain_mark(s,CB_DOMAIN_BODY,now);return true;
    case 0x400:
        if(!cb_trip_decode(f,&s->trip)) return false;
        cb_domain_mark(s,CB_DOMAIN_TRIP,now);return true;
    case 0x2a0:
        if(!cb_climate_decode(f,&s->climate)) return false;
        cb_domain_mark(s,CB_DOMAIN_CLIMATE,now);return true;
    case 0x460:
        if(!cb_belt_decode(f,&s->belts)) return false;
        cb_domain_mark(s,CB_DOMAIN_BELTS,now);return true;
    case 0x265: cb_signal_set(&s->turns,(v>>5)&3,now); return true;
    case 0x285:
        if(v!=0 && v!=0x40 && v!=0x60) { s->ignition.valid=false; return false; }
        cb_signal_set(&s->ignition,v,now); return true;
    case 0x420:
        if(v==255) { s->coolant.valid=false; return false; }
        cb_signal_set(&s->coolant,(int16_t)v-40,now); return true;
    default: return false;
    }
}
#endif
