#ifndef CB_ENGINE_H
#define CB_ENGINE_H
#include "can.h"
typedef struct { uint16_t rpm,speed_centi; uint8_t pedal_half; bool rpm_valid,speed_valid; } cb_motion_candidate;
static inline uint16_t cb_be16(const uint8_t *p) { return (uint16_t)((uint16_t)p[0]<<8)|p[1]; }
static inline bool cb_motion_decode(const cb_can_frame *f,cb_motion_candidate *v) {
 if(f->extended||f->remote||f->id!=0x201||f->len!=8) return false;
 *v=(cb_motion_candidate){0};
 v->rpm=cb_be16(f->data);v->speed_centi=cb_be16(f->data+4);v->pedal_half=f->data[6];
 v->rpm_valid=v->rpm!=0x8000;v->speed_valid=v->speed_centi!=0x8000;
 return true;
}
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
