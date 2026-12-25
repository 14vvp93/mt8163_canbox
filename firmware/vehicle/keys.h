#ifndef CB_KEYS_H
#define CB_KEYS_H
#include <stdint.h>
#include <stdbool.h>
typedef enum { CB_KEY_NONE, CB_KEY_VOL_UP, CB_KEY_VOL_DOWN, CB_KEY_NEXT, CB_KEY_PREV, CB_KEY_MODE, CB_KEY_MUTE, CB_KEY_UNKNOWN } cb_key;
typedef struct { uint16_t low,high; cb_key key; } cb_key_band;
static inline cb_key cb_key_classify(uint16_t adc,const cb_key_band *bands,unsigned count) {
 cb_key result=CB_KEY_UNKNOWN;
 for(unsigned i=0;i<count;++i) {
  if(adc<bands[i].low||adc>bands[i].high) continue;
  if(result!=CB_KEY_UNKNOWN||bands[i].key>=CB_KEY_UNKNOWN) return CB_KEY_UNKNOWN;
  result=bands[i].key;
 }
 return result;
}
typedef struct { cb_key stable,candidate; uint32_t since,last; bool initialized,tracking; } cb_keys;
typedef struct { cb_key released,pressed; bool lost; } cb_key_event;
enum { CB_KEY_DEBOUNCE_MS=50, CB_KEY_STALE_MS=100 };
static inline cb_key_event cb_keys_cancel(cb_keys *s) {
 cb_key_event e={.released=s->stable,.lost=s->initialized||s->tracking};
 *s=(cb_keys){0};return e;
}
/* Require stable idle at startup and after loss before accepting presses. */
static inline cb_key_event cb_keys_sample(cb_keys *s,cb_key key,uint32_t now) {
 cb_key_event e={0};
 if(key>=CB_KEY_UNKNOWN) return cb_keys_cancel(s);
 if(s->tracking&&(uint32_t)(now-s->last)>CB_KEY_STALE_MS) e=cb_keys_cancel(s);
 if(!s->initialized&&key!=CB_KEY_NONE){s->tracking=false;return e;}
 s->last=now;
 if(!s->tracking||key!=s->candidate){
  s->tracking=true;s->candidate=key;s->since=now;return e;
 }
 if((uint32_t)(now-s->since)<CB_KEY_DEBOUNCE_MS)return e;
 if(!s->initialized){s->initialized=true;return e;}
 if(key!=s->stable){e.released=s->stable;e.pressed=key;s->stable=key;}
 return e;
}
static inline cb_key_event cb_keys_expire(cb_keys *s,uint32_t now) {
 if(s->tracking&&(uint32_t)(now-s->last)>CB_KEY_STALE_MS)return cb_keys_cancel(s);
 return (cb_key_event){0};
}
#endif
