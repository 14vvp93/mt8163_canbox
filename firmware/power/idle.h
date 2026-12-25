#ifndef CB_IDLE_H
#define CB_IDLE_H
#include <stdbool.h>
#include <stdint.h>
/* Policy only. No deep sleep or output changes without board qualification. */
typedef struct { uint32_t last_activity; bool observed; } cb_idle;
static inline void cb_idle_activity(cb_idle *p,uint32_t now) { p->last_activity=now;p->observed=true; }
static inline bool cb_idle_candidate(const cb_idle *p,uint32_t now,bool link,bool pending,bool ignition_off) {
 return p->observed && ignition_off && !link && !pending && (uint32_t)(now-p->last_activity)>=5000;
}
/* Preserve explicit ignition-off evidence across telemetry expiry.
 * Unknown or invalid input is not evidence of ignition-off. */
typedef struct { cb_idle idle; bool off_confirmed; } cb_sleep_policy;
static inline void cb_sleep_ignition(cb_sleep_policy *p,uint32_t now,bool valid,bool off) {
 cb_idle_activity(&p->idle,now);
 p->off_confirmed=valid&&off;
}
static inline bool cb_sleep_candidate(const cb_sleep_policy *p,uint32_t now,bool link,bool pending) {
 return cb_idle_candidate(&p->idle,now,link,pending,p->off_confirmed);
}
#endif
