#include "trip_schedule.h"
#include <assert.h>
static unsigned n;static cb_can_frame last;static bool ok=true;
static bool tx(void *ctx,const cb_can_frame *f){(void)ctx;if(!ok)return false;++n;last=*f;return true;}
int main(void){
 cb_trip_schedule s={0};
 cb_trip_schedule_step(&s,0,tx,0);assert(!n);
 cb_trip_schedule_start(&s,0);
 cb_trip_schedule_step(&s,0,tx,0);assert(n==1&&last.data[4]==0x20);
 cb_trip_schedule_step(&s,211,tx,0);assert(n==1);
 cb_trip_schedule_step(&s,212,tx,0);assert(n==2&&last.data[4]==0xa0);
 assert(!cb_trip_schedule_action(&s,CB_CLOCK_ENTER,213));
 assert(cb_trip_schedule_action(&s,CB_TRIP_ENTER,213));
 assert(cb_trip_schedule_action(&s,CB_TRIP_PAGE,213));
 cb_trip_schedule_step(&s,213,tx,0);assert(last.data[4]==0x28);
 cb_trip_schedule_step(&s,214,tx,0);assert(s.remaining==2);
 cb_trip_schedule_step(&s,215,tx,0);assert(s.remaining==1&&s.due==285);
 cb_trip_schedule_step(&s,285,tx,0);cb_trip_schedule_step(&s,286,tx,0);cb_trip_schedule_step(&s,287,tx,0);
 assert(s.release&&s.due==317);
 cb_trip_schedule_step(&s,288,tx,0);assert(last.id==0x50c&&s.radio_due==908);
 cb_trip_schedule_step(&s,317,tx,0);assert(last.data[4]==0x20);
 cb_trip_schedule_step(&s,318,tx,0);cb_trip_schedule_step(&s,319,tx,0);assert(!s.release&&s.due==529);
 assert(cb_trip_schedule_action(&s,CB_TRIP_RESET,320));
 ok=false;cb_trip_schedule_step(&s,320,tx,0);cb_trip_schedule_step(&s,400,tx,0);
 assert(s.fault&&!s.enabled&&s.remaining==10);
 return 0;
}
