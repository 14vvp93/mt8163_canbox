#ifndef CB_CRITICAL_H
#define CB_CRITICAL_H
#include <stdint.h>
/* Preserve caller PRIMASK, including nested critical sections. */
static inline uint32_t cb_irq_save(void) {
 uint32_t mask;
 __asm__ volatile("mrs %0, primask\ncpsid i" : "=r"(mask) :: "memory");
 return mask;
}
static inline void cb_irq_restore(uint32_t mask) {
 __asm__ volatile("msr primask, %0" :: "r"(mask) : "memory");
}
#endif
