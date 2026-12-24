#ifndef CB_VEHICLE_STATE_H
#define CB_VEHICLE_STATE_H
#include "can.h"
typedef struct { int16_t value; uint32_t updated; bool valid; } cb_signal;
typedef struct { cb_signal turns, ignition, coolant; } cb_vehicle;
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
