#ifndef CB_TRIP_H
#define CB_TRIP_H
#include "engine.h"
typedef struct { uint16_t instant,average,range; uint8_t average_speed,units,valid; } cb_trip_candidate;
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
#endif
