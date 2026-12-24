#ifndef CB_WATCHDOG_H
#define CB_WATCHDOG_H
#include "health.h"
/* Backend is supplied only after board qualification. */
typedef void (*cb_watchdog_feed)(void *);
static inline bool cb_watchdog_service(cb_health *h,uint32_t now,cb_watchdog_feed feed,void *ctx) {
 if(!feed || !cb_health_feed_due(h,now)) return false;
 feed(ctx);
 return true;
}
#endif
