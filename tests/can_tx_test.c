#include "can_tx.h"
#include <assert.h>
static uint32_t regs[128];static unsigned writes;
static uint32_t rd(void *ctx,uint32_t a){(void)ctx;return regs[a/4];}
static void wr(void *ctx,uint32_t a,uint32_t v){(void)ctx;regs[a/4]=v;++writes;}
int main(void){
 cb_mmio io={0,rd,wr};cb_can_tx s={0};cb_tx_gate g={0};
 cb_can_frame f={.id=0x50c,.len=3,.data={0x11,2,0}};
 assert(cb_can_tx_submit(&s,&io,0,&g,&f)==CB_TX_DENIED&&!writes);
 g.qualified=g.active=true;regs[CB_TX_TSR/4]=CB_TX_EMPTY;
 assert(cb_can_tx_submit(&s,&io,0,&g,&f)==CB_TX_PENDING);
 assert(regs[CB_TX_MB0/4]==((0x50cu<<21)|1u)&&regs[(CB_TX_MB0+8)/4]==0x211);
 regs[CB_TX_TSR/4]=0;
 assert(cb_can_tx_poll(&s,&io,0,&g)==CB_TX_PENDING);
 regs[CB_TX_TSR/4]=CB_TX_RQCP|CB_TX_OK|CB_TX_EMPTY;
 assert(cb_can_tx_poll(&s,&io,0,&g)==CB_TX_COMPLETE&&!s.pending);
 regs[CB_TX_TSR/4]=CB_TX_EMPTY;
 assert(cb_can_tx_submit(&s,&io,0,&g,&f)==CB_TX_PENDING);
 regs[CB_CAN_ESR/4]=CB_CAN_BUS_OFF;
 assert(cb_can_tx_poll(&s,&io,0,&g)==CB_TX_FAILED&&g.fault);
 assert(regs[CB_TX_TSR/4]==CB_TX_ABORT);
 assert(cb_can_tx_submit(&s,&io,0,&g,&f)==CB_TX_DENIED);
 assert(!cb_can_tx_abort_done(&s,&io,0));
 unsigned before=writes;cb_can_tx_abort(&s,&io,0,&g);assert(writes==before);
 regs[CB_TX_TSR/4]=CB_TX_EMPTY|CB_TX_RQCP;
 assert(cb_can_tx_abort_done(&s,&io,0)&&!s.pending&&!s.aborting&&g.fault);
 return 0;
}
