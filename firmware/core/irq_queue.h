#ifndef CB_IRQ_QUEUE_H
#define CB_IRQ_QUEUE_H
#include <stdatomic.h>
#include <stdint.h>
#include <stdbool.h>
#include "can.h"
_Static_assert(ATOMIC_INT_LOCK_FREE==2,"ISR indices must be lock-free");
#define CB_SPSC(name,type,cap) \
typedef struct { type data[cap]; atomic_uint head,tail; } name; \
static inline bool name##_push(name *q,type v) { \
 unsigned h=atomic_load_explicit(&q->head,memory_order_relaxed); \
 unsigned t=atomic_load_explicit(&q->tail,memory_order_acquire); \
 if(h-t==(cap)) return false; \
 q->data[h&((cap)-1)]=v; \
 atomic_store_explicit(&q->head,h+1,memory_order_release); return true; \
} \
static inline bool name##_pop(name *q,type *v) { \
 unsigned t=atomic_load_explicit(&q->tail,memory_order_relaxed); \
 unsigned h=atomic_load_explicit(&q->head,memory_order_acquire); \
 if(h==t) return false; \
 *v=q->data[t&((cap)-1)]; \
 atomic_store_explicit(&q->tail,t+1,memory_order_release); return true; \
}
typedef struct { cb_can_frame frame; uint32_t tick; } cb_can_event;
CB_SPSC(cb_can_ring,cb_can_event,32)
CB_SPSC(cb_uart_ring,uint8_t,512)
#undef CB_SPSC
#endif
