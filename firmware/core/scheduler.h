#ifndef CB_SCHEDULER_H
#define CB_SCHEDULER_H
#include <stdint.h>
typedef struct { uint32_t last, period; } cb_timer;
/* Initialize last to current tick. Call at least once per tick-counter wrap. */
static inline int cb_due(cb_timer *t, uint32_t now) {
    if (!t->period || (uint32_t)(now-t->last) < t->period) return 0;
    t->last = now; /* skip missed periods; never burst */
    return 1;
}
#endif
