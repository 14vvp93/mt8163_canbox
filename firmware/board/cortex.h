#ifndef CB_CORTEX_H
#define CB_CORTEX_H
#include "mmio.h"
#include "systick.h"
enum { CB_IRQ_LIMIT=112 };
static inline bool cb_nvic_enable(const cb_mmio *io,unsigned irq) {
    if(irq>=CB_IRQ_LIMIT) return false;
    io->write(io->ctx,0xe000e100u+4u*(irq/32),1u<<(irq%32));
    return true;
}
static inline bool cb_nvic_disable(const cb_mmio *io,unsigned irq) {
    if(irq>=CB_IRQ_LIMIT) return false;
    io->write(io->ctx,0xe000e180u+4u*(irq/32),1u<<(irq%32));
    return true;
}
static inline bool cb_nvic_clear(const cb_mmio *io,unsigned irq) {
    if(irq>=CB_IRQ_LIMIT) return false;
    io->write(io->ctx,0xe000e280u+4u*(irq/32),1u<<(irq%32));
    return true;
}
static inline bool cb_systick_start(const cb_mmio *io,uint32_t hz) {
    uint32_t reload;
    if(!cb_systick_reload(hz,&reload)) return false;
    io->write(io->ctx,0xe000e010u,0);
    io->write(io->ctx,0xe000e014u,reload);
    io->write(io->ctx,0xe000e018u,0);
    io->write(io->ctx,0xe000e010u,7);
    return true;
}
#endif
