#ifndef CB_HEALTH_H
#define CB_HEALTH_H
#include <stdint.h>
#include <stdbool.h>
enum { CB_HEALTH_CLOCK=1, CB_HEALTH_CAN=2, CB_HEALTH_UART=4, CB_HEALTH_LOOP=8,
       CB_HEALTH_ALL=15 };
typedef struct { uint32_t last; uint8_t seen; bool fault; } cb_health;
static inline void cb_health_mark(cb_health *h,uint8_t bits) { h->seen|=bits&CB_HEALTH_ALL; }
static inline void cb_health_fault(cb_health *h) { h->fault=true; }
static inline bool cb_health_feed_due(cb_health *h,uint32_t now) {
    uint32_t elapsed=now-h->last;
    if(h->fault) return false;
    if(elapsed>250) { h->fault=true; return false; }
    if(elapsed<50 || h->seen!=CB_HEALTH_ALL) return false;
    h->last=now; h->seen=0; return true;
}
#endif
