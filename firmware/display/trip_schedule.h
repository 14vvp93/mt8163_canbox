#ifndef CB_TRIP_SCHEDULE_H
#define CB_TRIP_SCHEDULE_H
#include "trip_wire.h"
#include "trip_control.h"
typedef struct {
 uint32_t due,radio_due,started;
 uint8_t startup,index,remaining;
 bool active,clock,release,short_info,group,fault,enabled,radio;
 cb_can_frame frames[3];
} cb_trip_schedule;
/* Callback reports completed successful transmission, not mailbox admission.
 * False means pending or failed; caller must abort outstanding TX on fault. */
typedef bool (*cb_trip_tx)(void *,const cb_can_frame *);
static inline void cb_trip_schedule_start(cb_trip_schedule *s,uint32_t now) {
 *s=(cb_trip_schedule){0};s->enabled=true;s->due=now;s->radio_due=now;
}
static inline bool cb_trip_schedule_action(cb_trip_schedule *s,cb_trip_action a,uint32_t now) {
 if(!s->enabled||s->fault||s->startup<2||s->group) return false;
 if(a==CB_TRIP_EXIT) {
  s->active=false;s->release=s->remaining||s->release;s->remaining=0;s->short_info=false;s->due=now;return true;
 }
 if(s->remaining||s->release) return false;
 switch(a) {
 case CB_TRIP_ENTER:s->active=true;break;
 case CB_TRIP_PAGE:if(!s->active)return false;s->remaining=2;s->short_info=true;s->clock=false;break;
 case CB_TRIP_RESET:if(!s->active)return false;s->remaining=CB_TRIP_LONG_GROUPS;s->clock=false;break;
 case CB_CLOCK_ENTER:if(!s->active)return false;s->remaining=CB_TRIP_LONG_GROUPS;s->clock=true;break;
 case CB_CLOCK_STEP:if(!s->active)return false;s->remaining=1;s->clock=true;break;
 default:return false;
 }
 s->due=now;return true;
}
static inline void cb_trip_schedule_step(cb_trip_schedule *s,uint32_t now,cb_trip_tx tx,void *ctx) {
 if(!s->enabled||s->fault||!tx)return;
 if(!s->group) {
  bool display_due=(int32_t)(now-s->due)>=0;
  bool radio_due=s->startup==2&&(int32_t)(now-s->radio_due)>=0;
  if(!display_due&&!radio_due)return;
  s->radio=!display_due&&radio_due;
  s->group=true;s->index=0;s->started=now;
  if(s->radio) s->frames[0]=cb_trip_wire_radio();
  else if(s->startup<2) s->frames[0]=cb_trip_wire_control(s->startup?CB_WIRE_IDLE:CB_WIRE_MENU);
  else {
   s->frames[0]=cb_trip_wire_control(s->remaining?(s->clock?CB_WIRE_CLOCK:CB_WIRE_INFO):(s->active?CB_WIRE_MENU:CB_WIRE_IDLE));
   s->frames[1]=cb_trip_wire_text(false,s->active?"TripComputer":"            ");
   s->frames[2]=cb_trip_wire_text(true,s->active?"TripComputer":"            ");
  }
 }
 if((uint32_t)(now-s->started)>=80) {s->fault=true;s->enabled=false;return;}
 if(!tx(ctx,&s->frames[s->index]))return;
 if(++s->index<(s->radio||s->startup<2?1:3))return;
 s->group=false;
 if(s->radio){s->radio=false;s->radio_due=s->started+CB_RADIO_PERIOD;return;}
 s->due=s->started+CB_TRIP_PERIOD;
 if(s->startup<2){++s->startup;s->due=now+CB_TRIP_PERIOD;return;}
 if(s->remaining) {
  --s->remaining;
  if(s->short_info)s->due=now+(s->remaining?CB_TRIP_SHORT_REPEAT:CB_TRIP_SHORT_RELEASE);
  if(!s->remaining){s->release=true;s->short_info=false;}
 } else if(s->release){s->release=false;s->clock=false;}
}
#endif
