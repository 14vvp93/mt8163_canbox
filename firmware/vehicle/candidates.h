#ifndef CB_CANDIDATES_H
#define CB_CANDIDATES_H
#include "can.h"
/* Reference formulas, not calibrated physical signals. Never drive outputs. */
typedef struct { uint16_t rpm,speed_centi; uint8_t pedal_half; bool rpm_valid,speed_valid; } cb_motion_candidate;
typedef struct { uint8_t doors,flags; int16_t ambient; } cb_body_candidate;
static inline uint16_t cb_be16(const uint8_t *p) { return (uint16_t)((uint16_t)p[0]<<8)|p[1]; }
static inline bool cb_motion_decode(const cb_can_frame *f,cb_motion_candidate *v) {
 if(f->extended||f->remote||f->id!=0x201||f->len!=8) return false;
 *v=(cb_motion_candidate){0};
 v->rpm=cb_be16(f->data);v->speed_centi=cb_be16(f->data+4);v->pedal_half=f->data[6];
 v->rpm_valid=v->rpm!=0x8000;v->speed_valid=v->speed_centi!=0x8000;
 return true;
}
static inline bool cb_body_decode(const cb_can_frame *f,cb_body_candidate *v) {
 if(f->extended||f->remote||f->id!=0x433||f->len!=8) return false;
 v->doors=f->data[0]&0xf8;v->flags=f->data[3];
 v->ambient=(int16_t)((((f->data[5]&3u)*64u+(f->data[6]>>2)+40u)&255u))-100;
 return true;
}
#endif
