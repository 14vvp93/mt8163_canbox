#ifndef CB_BODY_H
#define CB_BODY_H
#include "can.h"
typedef struct { uint8_t doors,flags; int16_t ambient; } cb_body_candidate;
static inline bool cb_body_decode(const cb_can_frame *f,cb_body_candidate *v) {
 if(f->extended||f->remote||f->id!=0x433||f->len!=8) return false;
 v->doors=f->data[0]&0xf8;v->flags=f->data[3];
 v->ambient=(int16_t)((((f->data[5]&3u)*64u+(f->data[6]>>2)+40u)&255u))-100;
 return true;
}
static inline bool cb_belt_decode(const cb_can_frame *f,uint8_t *bits) {
 if(f->extended||f->remote||f->id!=0x460||f->len!=8) return false;
 *bits=(f->data[1]>>5)&3;return true;
}
#endif
