#ifndef CB_WATCHDOG_H
#define CB_WATCHDOG_H
#include "health.h"
/* Backend is supplied only after board qualification. */
typedef bool (*cb_watchdog_feed)(void *);
static inline bool cb_watchdog_service(cb_health *h,uint32_t now,cb_watchdog_feed feed,void *ctx) {
 if(!cb_health_feed_due(h,now) || !feed) return false;
 if(!feed(ctx)) return false;
 cb_health_fed(h,now);
 return true;
}
#endif
