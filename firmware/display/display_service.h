#ifndef CB_DISPLAY_SERVICE_H
#define CB_DISPLAY_SERVICE_H
#include "trip_schedule.h"
#include "can_tx.h"
typedef struct {
 cb_trip_control control;
 cb_trip_schedule schedule;
 cb_can_tx tx;
 cb_trip_action pending;
 bool fault;
} cb_display_service;
typedef struct { cb_display_service *service;const cb_mmio *io;uint32_t base;cb_tx_gate *gate; } cb_display_io;
static inline void cb_display_stop(cb_display_service *s,const cb_mmio *io,uint32_t base,cb_tx_gate *gate) {
 cb_can_tx_abort(&s->tx,io,base,gate);
 (void)cb_can_tx_abort_done(&s->tx,io,base);
 s->fault=true;s->schedule.enabled=false;s->pending=CB_TRIP_NO_ACTION;
 s->control=(cb_trip_control){0};
}
static inline bool cb_display_tx(void *ctx,const cb_can_frame *f) {
 cb_display_io *d=ctx;
 cb_tx_result result=d->service->tx.pending?
  cb_can_tx_poll(&d->service->tx,d->io,d->base,d->gate):
  cb_can_tx_submit(&d->service->tx,d->io,d->base,d->gate,f);
 if(result==CB_TX_FAILED||result==CB_TX_DENIED)d->service->fault=true;
 return result==CB_TX_COMPLETE;
}
static inline void cb_display_action(cb_display_service *s,cb_trip_action a) {
 if(!a||s->fault||!s->schedule.enabled)return;
 if(a==CB_TRIP_EXIT){s->pending=a;return;}
 if(s->pending){s->fault=true;return;}
 s->pending=a;
}
static inline void cb_display_key(cb_display_service *s,cb_key key,bool pressed,uint32_t now) {
 if(s->fault||!s->schedule.enabled||s->schedule.startup<2)return;
 cb_display_action(s,cb_trip_key(&s->control,key,pressed,now));
}
static inline void cb_display_input_lost(cb_display_service *s) {
 cb_trip_cancel(&s->control);
 if(s->schedule.enabled&&!s->fault){s->control.mode=CB_TRIP_IDLE;s->pending=CB_TRIP_EXIT;}
}
/* Loss must take precedence over synthetic release edges. */
static inline void cb_display_event(cb_display_service *s,cb_key_event e,uint32_t now) {
 if(e.lost){cb_display_input_lost(s);return;}
 if(e.released)cb_display_key(s,e.released,false,now);
 if(e.pressed)cb_display_key(s,e.pressed,true,now);
}
static inline void cb_display_step(cb_display_service *s,const cb_mmio *io,uint32_t base,cb_tx_gate *gate,uint32_t now) {
 if(!s->schedule.enabled&&!s->fault)return;
 if(s->fault||!cb_tx_allowed(gate)||cb_can_bus_off(io,base)){
  cb_display_stop(s,io,base,gate);return;
 }
 cb_display_action(s,cb_trip_tick(&s->control,now));
 if(s->pending&&cb_trip_schedule_action(&s->schedule,s->pending,now))s->pending=CB_TRIP_NO_ACTION;
 cb_display_io d={s,io,base,gate};
 cb_trip_schedule_step(&s->schedule,now,cb_display_tx,&d);
 if(s->fault||s->schedule.fault)cb_display_stop(s,io,base,gate);
}
#endif
