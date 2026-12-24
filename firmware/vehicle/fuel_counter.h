#ifndef CB_FUEL_COUNTER_H
#define CB_FUEL_COUNTER_H
#include "can.h"
typedef struct { uint32_t steps,tick,gaps; uint8_t previous; bool seen; } cb_fuel_counter;
/* Caller supplies qualified maximum interval and increment; zero disables accumulation. */
static inline void cb_fuel_break(cb_fuel_counter *s) {
 if(s->seen) ++s->gaps;
 s->seen=false;
}
static inline bool cb_fuel_observe(cb_fuel_counter *s,const cb_can_frame *f,uint32_t now,uint32_t max_gap,uint8_t max_step) {
 if(f->extended||f->remote||f->id!=0x420||f->len!=8) return false;
 uint8_t current=f->data[2],delta=(uint8_t)(current-s->previous);
 if(s->seen) {
  if(max_gap && max_step && (uint32_t)(now-s->tick)<=max_gap && delta<=max_step) s->steps+=delta;
  else ++s->gaps;
 }
 s->previous=current;s->tick=now;s->seen=true;
 return true;
}
#endif
