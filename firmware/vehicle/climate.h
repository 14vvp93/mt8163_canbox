#ifndef CB_CLIMATE_H
#define CB_CLIMATE_H
#include "can.h"
typedef struct { uint8_t setpoint_half,fan; bool on,setpoint_valid,ambient_selected; } cb_climate_candidate;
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
#endif
