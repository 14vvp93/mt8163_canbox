#ifndef CB_SAMPLES_H
#define CB_SAMPLES_H
#include "can.h"
#include <string.h>
enum { CB_SAMPLE_COUNT=10 };
static const uint16_t cb_sample_ids[CB_SAMPLE_COUNT]={0x201,0x420,0x265,0x433,0x285,0x400,0x460,0x2a0,0x295,0x43e};
static const uint8_t cb_sample_lengths[CB_SAMPLE_COUNT]={8,8,2,8,3,8,8,4,7,8};
typedef struct { uint8_t data[8]; uint32_t updated; bool valid,dirty; } cb_sample;
typedef struct { cb_sample slots[CB_SAMPLE_COUNT]; } cb_samples;
static inline bool cb_samples_observe(cb_samples *s,const cb_can_frame *f,uint32_t now) {
    if(f->extended || f->remote) return false;
    for(unsigned i=0;i<CB_SAMPLE_COUNT;++i) {
        if(f->id!=cb_sample_ids[i] || f->len!=cb_sample_lengths[i]) continue;
        cb_sample *p=&s->slots[i];
        p->dirty=p->dirty || !p->valid || memcmp(p->data,f->data,f->len)!=0;
        memcpy(p->data,f->data,f->len);
        p->updated=now; p->valid=true; return true;
    }
    return false;
}
static inline void cb_samples_expire(cb_samples *s,uint32_t now,uint32_t ttl) {
    for(unsigned i=0;i<CB_SAMPLE_COUNT;++i) {
        cb_sample *p=&s->slots[i];
        if(p->valid && (uint32_t)(now-p->updated)>=ttl) { p->valid=false; p->dirty=true; }
    }
}
#endif
