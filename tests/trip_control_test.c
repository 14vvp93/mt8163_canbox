#include "trip_control.h"
#include <assert.h>
int main(void) {
 cb_trip_control s={0};
 assert(!cb_trip_key(&s,CB_KEY_MODE,true,0));
 assert(!cb_trip_tick(&s,1499));
 assert(cb_trip_tick(&s,1500)==CB_TRIP_ENTER);
 assert(!cb_trip_key(&s,CB_KEY_MODE,false,1600));
 cb_trip_key(&s,CB_KEY_NEXT,true,1700);
 assert(cb_trip_key(&s,CB_KEY_NEXT,false,1800)==CB_TRIP_PAGE);
 cb_trip_key(&s,CB_KEY_NEXT,true,1900);
 assert(cb_trip_tick(&s,2600)==CB_TRIP_RESET);
 assert(!cb_trip_tick(&s,2700));
 assert(!cb_trip_key(&s,CB_KEY_NEXT,false,2800));
 cb_trip_key(&s,CB_KEY_PREV,true,2900);
 assert(!cb_trip_tick(&s,3600));
 assert(!cb_trip_tick(&s,4399));
 assert(cb_trip_tick(&s,4400)==CB_CLOCK_ENTER);
 assert(!cb_trip_key(&s,CB_KEY_PREV,false,4500));
 cb_trip_key(&s,CB_KEY_PREV,true,4600);
 assert(cb_trip_key(&s,CB_KEY_PREV,false,4700)==CB_CLOCK_STEP);
 cb_trip_key(&s,CB_KEY_MODE,true,4800);
 assert(cb_trip_key(&s,CB_KEY_MODE,false,4900)==CB_TRIP_EXIT);
 cb_trip_key(&s,CB_KEY_MODE,true,5000);cb_trip_cancel(&s);
 assert(!cb_trip_tick(&s,6000));
 cb_trip_key(&s,CB_KEY_MODE,true,6100);
 assert(cb_trip_tick(&s,7600)==CB_TRIP_ENTER);
 assert(cb_trip_tick(&s,17600)==CB_TRIP_EXIT);
 return 0;
}
