#ifndef CB_CAN_H
#define CB_CAN_H
#include "mmio.h"
#include <stdbool.h>
typedef struct { uint32_t id; uint8_t len; bool extended,remote; uint8_t data[8]; } cb_can_frame;
/* Candidate N32 bxCAN-compatible layout; bench qualification required. */
enum { CB_CAN_RF0=0x0c, CB_CAN_ESR=0x18, CB_CAN_RX0=0x1b0,
       CB_CAN_RELEASE=1u<<5, CB_CAN_BUS_OFF=1u<<2 };
typedef enum { CB_CAN_EMPTY, CB_CAN_FRAME, CB_CAN_INVALID } cb_can_rx;
static inline bool cb_can_bus_off(const cb_mmio *io,uint32_t base) {
    return (io->read(io->ctx,base+CB_CAN_ESR)&CB_CAN_BUS_OFF)!=0;
}
static inline cb_can_rx cb_can_read(const cb_mmio *io,uint32_t base,cb_can_frame *f) {
    if(!(io->read(io->ctx,base+CB_CAN_RF0)&3u)) return CB_CAN_EMPTY;
    uint32_t a=base+CB_CAN_RX0;
    uint32_t id=io->read(io->ctx,a), dlc=io->read(io->ctx,a+4)&15u;
    uint32_t lo=io->read(io->ctx,a+8), hi=io->read(io->ctx,a+12);
    io->write(io->ctx,base+CB_CAN_RF0,CB_CAN_RELEASE);
    if(dlc>8) return CB_CAN_INVALID;
    f->extended=(id&4u)!=0; f->remote=(id&2u)!=0;
    f->id=f->extended?id>>3:id>>21; f->len=(uint8_t)dlc;
    for(unsigned i=0;i<8;++i)
        f->data[i]=(!f->remote && i<dlc)?(uint8_t)((i<4?lo:hi)>>(8*(i%4))):0;
    return CB_CAN_FRAME;
}
#endif
