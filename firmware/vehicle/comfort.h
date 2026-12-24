#ifndef CB_COMFORT_H
#define CB_COMFORT_H
#include "candidates.h"
/* Reference candidates only: physical scales and belt polarity unqualified. */
typedef struct { uint16_t instant,average,range; uint8_t average_speed,units,valid; } cb_trip_candidate;
typedef struct { uint8_t setpoint_half,fan; bool on,setpoint_valid,ambient_selected; } cb_climate_candidate;
static inline bool cb_trip_decode(const cb_can_frame *f,cb_trip_candidate *v) {
 if(f->extended||f->remote||f->id!=0x400||f->len!=8) return false;
 *v=(cb_trip_candidate){0};
 v->instant=cb_be16(f->data+2);v->average=cb_be16(f->data+4);v->range=cb_be16(f->data+6);
 v->units=f->data[0];v->average_speed=f->data[1];
 if(v->instant<65534u) v->valid|=1; else v->instant=0;
 if(v->average<65534u) v->valid|=2; else v->average=0;
 if(v->range<65534u) v->valid|=4; else v->range=0;
 return true;
}
static inline bool cb_climate_decode(const cb_can_frame *f,cb_climate_candidate *v) {
 if(f->extended||f->remote||f->id!=0x2a0||f->len!=4) return false;
 *v=(cb_climate_candidate){0};
 uint8_t t=f->data[1],fan=(f->data[3]>>3)&15;
 v->on=fan!=0;v->fan=fan?fan-1:0;v->ambient_selected=(f->data[0]&2)!=0;
 if(v->on&&(t>>4)<=9&&(t&15)<=9) {
  v->setpoint_half=(uint8_t)(2*(10*(t>>4)+(t&15))+((f->data[2]&56)!=0));
  v->setpoint_valid=true;
 }
 return true;
}
static inline bool cb_belt_decode(const cb_can_frame *f,uint8_t *bits) {
 if(f->extended||f->remote||f->id!=0x460||f->len!=8) return false;
 *bits=(f->data[1]>>5)&3;return true;
}
#endif
