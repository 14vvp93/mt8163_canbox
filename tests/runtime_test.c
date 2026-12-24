#include "runtime.h"
#include <assert.h>
typedef struct { uint32_t regs[256]; } mock;
static uint32_t rd(void *ctx,uint32_t a) { return ((mock*)ctx)->regs[a/4]; }
static void wr(void *ctx,uint32_t a,uint32_t v) {
    mock *m=ctx;
    if(a==CB_CAN_RF0 && (v&CB_CAN_RELEASE)) m->regs[a/4]=0;
    else m->regs[a/4]=v;
}
int main(void) {
    cb_runtime r={0}; mock m={0}; cb_mmio io={&m,rd,wr};
    m.regs[CB_CAN_RF0/4]=1; m.regs[CB_CAN_RX0/4]=0x265u<<21;
    m.regs[CB_CAN_RX0/4+1]=2; m.regs[CB_CAN_RX0/4+2]=0x60;
    cb_runtime_step(&r,&io,0,0x300,1);
    assert(r.can.frames==1 && r.vehicle.turns.valid && r.vehicle.turns.value==3);
    assert(!r.link.tx.count && !cb_tx_allowed(&r.gate));
    r.link.ready=true; r.link.last_rx=1;
    cb_runtime_step(&r,&io,0,0x300,2);
    assert(r.link.tx.count>0);
    cb_runtime_step(&r,&io,0,0x300,2001);
    assert(!r.vehicle.turns.valid && !r.samples.slots[2].valid);
    cb_runtime_step(&r,&io,0,0x300,3001); assert(!r.link.ready);
    cb_link l={0}; cb_packet p={.type=0x15,.len=255};
    assert(cb_link_enqueue(&l,&p) && l.tx.count>256);
    return 0;
}
