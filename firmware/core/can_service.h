#ifndef CB_CAN_SERVICE_H
#define CB_CAN_SERVICE_H
#include "can.h"
#include "tx_gate.h"
typedef struct { uint32_t frames, invalid, overruns; bool bus_off; } cb_can_stats;
typedef void (*cb_can_sink)(void *,const cb_can_frame *);
static inline void cb_can_poll(const cb_mmio *io,uint32_t base,cb_can_stats *s,cb_tx_gate *gate,cb_can_sink sink,void *ctx,unsigned budget) {
    if(cb_can_bus_off(io,base)) { s->bus_off=true; cb_tx_fault(gate); }
    if(io->read(io->ctx,base+CB_CAN_RF0)&16u) {
        ++s->overruns;
        io->write(io->ctx,base+CB_CAN_RF0,16u);
    }
    while(budget--) {
        cb_can_frame f;
        cb_can_rx result=cb_can_read(io,base,&f);
        if(result==CB_CAN_EMPTY) break;
        if(result==CB_CAN_INVALID) { ++s->invalid; continue; }
        ++s->frames;
        if(sink) sink(ctx,&f);
    }
}
#endif
