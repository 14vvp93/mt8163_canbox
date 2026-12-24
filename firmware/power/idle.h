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
#endif
