#include "watchdog.h"
#include <assert.h>
static bool feed(void *ctx) { ++*(unsigned *)ctx; return true; }
static bool reject(void *ctx) { (void)ctx; return false; }
int main(void) {
 cb_health h={0}; unsigned count=0;
 cb_health_mark(&h,CB_HEALTH_ALL);
 assert(!cb_watchdog_service(&h,49,feed,&count));
 assert(!cb_watchdog_service(&h,50,0,&count));
 assert(!cb_watchdog_service(&h,50,reject,&count));
 assert(h.last==0 && h.seen==CB_HEALTH_ALL);
 assert(cb_watchdog_service(&h,51,feed,&count));
 assert(h.last==51 && h.seen==0);
 assert(count==1);
 assert(!cb_watchdog_service(&h,100,feed,&count));
 cb_health_mark(&h,CB_HEALTH_ALL);
 assert(!cb_watchdog_service(&h,142,feed,&count));
 assert(h.fault && count==1);
 return 0;
}
