#ifndef CB_MMIO_H
#define CB_MMIO_H
#include <stdint.h>
typedef struct {
    void *ctx;
    uint32_t (*read)(void *, uint32_t);
    void (*write)(void *, uint32_t, uint32_t);
} cb_mmio;
static inline void cb_update(const cb_mmio *io,uint32_t addr,uint32_t mask,uint32_t value) {
    io->write(io->ctx,addr,(io->read(io->ctx,addr)&~mask)|(value&mask));
}
#endif
