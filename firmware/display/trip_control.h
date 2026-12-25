#ifndef CB_TRIP_CONTROL_H
#define CB_TRIP_CONTROL_H
#include "keys.h"
typedef enum { CB_TRIP_IDLE, CB_TRIP_MENU, CB_TRIP_CLOCK } cb_trip_mode;
typedef enum { CB_TRIP_NO_ACTION, CB_TRIP_ENTER, CB_TRIP_EXIT, CB_TRIP_PAGE, CB_TRIP_RESET, CB_CLOCK_ENTER, CB_CLOCK_STEP } cb_trip_action;
typedef struct { cb_trip_mode mode; cb_key held; uint32_t pressed,activity; bool consumed; } cb_trip_control;
static inline void cb_trip_cancel(cb_trip_control *s) { s->held=CB_KEY_NONE;s->consumed=false; }
static inline cb_trip_action cb_trip_tick(cb_trip_control *s,uint32_t now) {
 if(s->mode!=CB_TRIP_IDLE&&(uint32_t)(now-s->activity)>=10000) {
  s->mode=CB_TRIP_IDLE;cb_trip_cancel(s);return CB_TRIP_EXIT;
 }
 if(s->consumed||!s->held) return CB_TRIP_NO_ACTION;
 uint32_t duration=now-s->pressed;
 cb_trip_action a=CB_TRIP_NO_ACTION;
 if(s->held==CB_KEY_MODE&&s->mode==CB_TRIP_IDLE&&duration>=1500) {
  s->mode=CB_TRIP_MENU;a=CB_TRIP_ENTER;
 } else if(s->mode!=CB_TRIP_IDLE&&duration>=700) {
  if(s->held==CB_KEY_NEXT&&s->mode==CB_TRIP_MENU) a=CB_TRIP_RESET;
  if(s->held==CB_KEY_PREV&&duration>=1500) { s->mode=CB_TRIP_CLOCK;a=CB_CLOCK_ENTER; }
 }
 if(a!=CB_TRIP_NO_ACTION) { s->consumed=true;s->activity=now; }
 return a;
}
static inline cb_trip_action cb_trip_key(cb_trip_control *s,cb_key key,bool pressed,uint32_t now) {
 if(pressed) { if(key==s->held||key==CB_KEY_NONE||key==CB_KEY_UNKNOWN)return CB_TRIP_NO_ACTION; s->held=key;s->pressed=now;s->activity=now;s->consumed=false;return CB_TRIP_NO_ACTION; }
 if(key!=s->held) return CB_TRIP_NO_ACTION;
 cb_trip_action a=cb_trip_tick(s,now);
 bool consumed=s->consumed;
 cb_trip_cancel(s);
 if(a!=CB_TRIP_NO_ACTION||consumed) return a;
 if(s->mode==CB_TRIP_IDLE) return CB_TRIP_NO_ACTION;
 s->activity=now;
 if(key==CB_KEY_MODE) { s->mode=CB_TRIP_IDLE;return CB_TRIP_EXIT; }
 if(key==CB_KEY_NEXT&&s->mode==CB_TRIP_MENU) return CB_TRIP_PAGE;
 if(key==CB_KEY_PREV&&s->mode==CB_TRIP_CLOCK) return CB_CLOCK_STEP;
 return CB_TRIP_NO_ACTION;
}
#endif
