#ifndef CB_QUEUE_H
#define CB_QUEUE_H
#include <stddef.h>
#include <stdint.h>
/* Single execution context only; ISR sharing requires external synchronization. */
enum { CB_QUEUE_CAP = 256 };
typedef struct { uint8_t data[CB_QUEUE_CAP]; size_t head, count; } cb_queue;
static inline int cb_push(cb_queue *q, uint8_t b) {
    if (q->count == CB_QUEUE_CAP) return 0;
    q->data[(q->head + q->count) % CB_QUEUE_CAP] = b;
    ++q->count; return 1;
}
static inline int cb_pop(cb_queue *q, uint8_t *b) {
    if (!q->count) return 0;
    *b = q->data[q->head]; q->head = (q->head+1)%CB_QUEUE_CAP;
    --q->count; return 1;
}
#endif
