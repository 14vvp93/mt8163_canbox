#include "watchdog.h"
#include <assert.h>
static void feed(void *ctx) { ++*(unsigned *)ctx; }
int main(void) {
 cb_health h={0}; unsigned count=0;
 cb_health_mark(&h,CB_HEALTH_ALL);
 assert(!cb_watchdog_service(&h,49,feed,&count));
 assert(!cb_watchdog_service(&h,50,0,&count));
 assert(cb_watchdog_service(&h,50,feed,&count));
 assert(count==1);
 assert(!cb_watchdog_service(&h,100,feed,&count));
 cb_health_mark(&h,CB_HEALTH_ALL);
 assert(!cb_watchdog_service(&h,301,feed,&count));
 assert(h.fault && count==1);
 return 0;
}
