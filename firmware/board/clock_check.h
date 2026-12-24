#ifndef CB_CLOCK_CHECK_H
#define CB_CLOCK_CHECK_H
#include "mmio.h"
#include <stdbool.h>
/* Stock observed RCC snapshot. Read-only qualification, not clock initialization. */
static inline bool cb_clock_stock_ready(const cb_mmio *io,uint32_t base) {
    const uint32_t ctrl=io->read(io->ctx,base);
    const uint32_t cfg=io->read(io->ctx,base+4);
    return (ctrl&0x03030000u)==0x03030000u &&
           (cfg&0x007fffffu)==0x00073c0fu;
}
#endif
