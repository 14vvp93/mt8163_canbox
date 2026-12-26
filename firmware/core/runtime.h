#ifndef CB_RUNTIME_H
#define CB_RUNTIME_H
#include "can_service.h"
#include "state.h"
#include "telemetry.h"
#include "link.h"
#include "decoded_service.h"
#include "fuel_service.h"
#include "domain_service.h"
#include "key_service.h"
#include "../power/idle.h"
typedef struct {
    cb_vehicle vehicle;
    cb_sleep_policy sleep;
    cb_fuel_counter fuel;
    cb_fuel_service fuel_service;
    cb_domain_service domains;
    cb_key_service keys;
    cb_samples samples;
    cb_telemetry telemetry;
    cb_decoded_service decoded;
    cb_link link;
    cb_can_stats can;
    cb_tx_gate gate;
    uint32_t now, reverse_tick;
    bool reverse_seen;
    cb_signal illumination;
} cb_runtime;
static inline bool cb_illumination_active(const cb_runtime *r,uint32_t now){
    return !r->can.bus_off && cb_signal_fresh(&r->illumination,now,CB_REVERSE_TTL_MS) && r->illumination.value;
}
static inline void cb_runtime_frame(void *ctx,const cb_can_frame *f) {
    cb_runtime *r=ctx;
    cb_idle_activity(&r->sleep.idle,r->now);
    if(!f->extended && f->id==0x79d){
        if(!f->remote && f->len>=1 && f->len<=8)
            cb_signal_set(&r->illumination,(f->data[0]&4u)!=0,r->now);
        else r->illumination.valid=false;
    }
    if(!f->extended && f->id==0x285) {
        bool valid=!f->remote && f->len==3 &&
            (f->data[0]==0 || f->data[0]==0x40 || f->data[0]==0x60);
        cb_sleep_ignition(&r->sleep,r->now,valid,valid && f->data[0]==0);
    }
    if(!f->extended && f->id==0x433) {
        bool valid=!f->remote && f->len==8;
        if(r->reverse_seen && (uint32_t)(r->now-r->reverse_tick)>=CB_REVERSE_TTL_MS)
            (void)cb_reverse_step(&r->link.reverse,r->now,false,false);
        r->reverse_seen=valid;
        r->reverse_tick=r->now;
        (void)cb_reverse_step(&r->link.reverse,r->now,valid,valid && (f->data[3]&2u)!=0);
    }
    if(cb_samples_observe(&r->samples,f,r->now)) {
        cb_vehicle_decode(&r->vehicle,f,r->now);
        if(f->id==0x420) {
            if(f->data[0]==255) cb_fuel_break(&r->fuel);
            else cb_fuel_observe(&r->fuel,f,r->now,250,32);
        }
        if(f->id==0x285 && f->data[0]!=0x60) cb_fuel_break(&r->fuel);
    }
}
static inline void cb_runtime_step(cb_runtime *r,const cb_mmio *io,uint32_t can_base,uint32_t uart_base,uint32_t now) {
    r->now=now;
    uint32_t overruns=r->can.overruns;
    cb_can_poll(io,can_base,&r->can,&r->gate,cb_runtime_frame,r,8);
    if(r->can.overruns!=overruns || r->can.bus_off ||
       (r->fuel.seen && (uint32_t)(now-r->fuel.tick)>250)) cb_fuel_break(&r->fuel);
    if(r->can.overruns!=overruns || r->can.bus_off ||
       (uint32_t)(now-r->reverse_tick)>=CB_REVERSE_TTL_MS) {
        r->reverse_seen=false;
        if(r->can.overruns!=overruns || r->can.bus_off)r->illumination.valid=false;
        (void)cb_reverse_step(&r->link.reverse,now,false,false);
    }
    cb_signal_expire(&r->vehicle.turns,now,CB_TELEMETRY_TTL);
    cb_signal_expire(&r->vehicle.ignition,now,CB_TELEMETRY_TTL);
    cb_signal_expire(&r->vehicle.coolant,now,CB_TELEMETRY_TTL);
 cb_domains_expire(&r->vehicle,now,CB_TELEMETRY_TTL);
    if(cb_link_poll(&r->link,io,uart_base,now,32))
        { cb_telemetry_resync(&r->telemetry,&r->samples); r->decoded.valid=false; r->fuel_service.attempted=false; r->domains.valid=0; cb_key_service_resync(&r->keys); }
    cb_decoded_offer(&r->decoded,&r->vehicle,now,r->link.ready,cb_link_data_enqueue,&r->link);
    cb_key_service_offer(&r->keys,now,r->link.ready,cb_link_data_enqueue,&r->link);
 cb_domain_offer(&r->domains,&r->vehicle,now,r->link.ready,cb_link_data_enqueue,&r->link);
 cb_fuel_offer(&r->fuel_service,&r->fuel,now,r->link.ready,cb_link_data_enqueue,&r->link);
    cb_telemetry_offer(&r->telemetry,&r->samples,now,r->link.ready,cb_link_raw_enqueue,&r->link);
}
#endif
