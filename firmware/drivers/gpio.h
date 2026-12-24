#ifndef CB_GPIO_H
#define CB_GPIO_H
#include <stdint.h>
/* Pure register-field helpers; no MMIO. */
static inline uint32_t cb_gpio_field(uint32_t old, unsigned pin, unsigned width, unsigned value) {
    if ((width!=1 && width!=2 && width!=4) || pin>=32u/width) return old;
    unsigned shift=pin*width;
    uint32_t mask=((UINT32_C(1)<<width)-1u)<<shift;
    return (old&~mask)|(((uint32_t)value<<shift)&mask);
}
#endif
