#ifndef CB_REVERSE_H
#define CB_REVERSE_H
#include <stdbool.h>
#include <stdint.h>
enum { CB_REVERSE_DEFAULT_MS=400, CB_REVERSE_MAX_MS=2000, CB_REVERSE_STEP_MS=10, CB_REVERSE_TTL_MS=500 };
typedef struct {
 uint32_t since;
 uint16_t delay_ms;
 bool configured, pending, active;
} cb_reverse;
static inline bool cb_reverse_configure(cb_reverse *r,uint16_t ms){
 if(ms>CB_REVERSE_MAX_MS||ms%CB_REVERSE_STEP_MS)return false;
 r->delay_ms=ms;r->configured=true;
 return true;
}
static inline bool cb_reverse_step(cb_reverse *r,uint32_t now,bool valid,bool engaged){
 if(!valid||!engaged){r->pending=false;r->active=false;return false;}
 if(r->active)return true;
 if(!r->pending){r->since=now;r->pending=true;}
 uint16_t delay=r->configured?r->delay_ms:CB_REVERSE_DEFAULT_MS;
 if((uint32_t)(now-r->since)>=delay){r->active=true;r->pending=false;}
 return r->active;
}
#endif
