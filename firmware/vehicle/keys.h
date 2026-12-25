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
typedef struct { cb_key stable,candidate; uint32_t since,last; bool initialized; } cb_keys;
typedef struct { cb_key released,pressed; bool lost; } cb_key_event;
static inline cb_key_event cb_keys_cancel(cb_keys *s) {
 cb_key_event e={.released=s->stable,.lost=true};*s=(cb_keys){0};return e;
}
/* Caller samples periodically; unknown input cancels immediately. */
static inline cb_key_event cb_keys_sample(cb_keys *s,cb_key key,uint32_t now) {
 cb_key_event e={0};
 if(key>=CB_KEY_UNKNOWN) return cb_keys_cancel(s);
 if(s->initialized&&(uint32_t)(now-s->last)>100) e=cb_keys_cancel(s);
 s->last=now;
 if(!s->initialized||key!=s->candidate) {
  s->initialized=true;s->candidate=key;s->since=now;return e;
 }
 if(key!=s->stable&&(uint32_t)(now-s->since)>=30) {
  e.released=s->stable;e.pressed=key;s->stable=key;
 }
 return e;
}
static inline cb_key_event cb_keys_expire(cb_keys *s,uint32_t now) {
 if(s->initialized&&(uint32_t)(now-s->last)>100) return cb_keys_cancel(s);
 return (cb_key_event){0};
}
#endif
