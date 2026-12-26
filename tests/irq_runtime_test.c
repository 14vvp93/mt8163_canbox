#include "uart_irq_control.h"
#include <assert.h>
#include <stdio.h>
static uint32_t esr,rf0;
static uint32_t rd(void *c,uint32_t a) { (void)c;return a==CB_CAN_ESR?esr:a==CB_CAN_RF0?rf0:0; }
static void wr(void *c,uint32_t a,uint32_t v) { (void)c;if(a==CB_CAN_RF0)rf0&=~v; }
int main(void) {
 cb_irq_runtime r={0}; cb_mmio io={0,rd,wr};
 cb_can_frame f={.id=0x265,.len=2,.data={0x60}};
 assert(cb_can_ring_push(&r.rx.can,(cb_can_event){f,0}));
 cb_irq_runtime_step(&r,&io,0,1); assert(r.app.vehicle.turns.valid&&r.app.vehicle.turns.updated==0);
 atomic_fetch_add(&r.rx.can_dropped,1);
 cb_irq_runtime_step(&r,&io,0,2); assert(!r.app.vehicle.turns.valid);
 r.app.link.ready=true; atomic_fetch_add(&r.rx.uart_fault,1);
 cb_irq_runtime_step(&r,&io,0,3); assert(!r.app.link.ready&&r.app.link.rx.discard);
 assert(r.reset_pending);
 cb_uart_session_reset(&r);
 uint8_t delimiter; assert(cb_uart_ring_pop(&r.tx,&delimiter)&&delimiter==0);
 assert(cb_push(&r.app.link.tx,42));
 cb_irq_runtime_step(&r,&io,0,4); uint8_t v;
 assert(cb_uart_ring_pop(&r.tx,&v)&&v==42);
 cb_can_frame rev={.id=0x433,.len=8,.data={0,0,0,2}};
 assert(cb_can_ring_push(&r.rx.can,(cb_can_event){rev,10}));
 cb_irq_runtime_step(&r,&io,0,10);
 assert(r.app.link.reverse.pending);
 assert(cb_can_ring_push(&r.rx.can,(cb_can_event){rev,410}));
 cb_irq_runtime_step(&r,&io,0,410);
 assert(r.app.link.reverse.active);
 rev.data[3]=0;
 assert(cb_can_ring_push(&r.rx.can,(cb_can_event){rev,420}));
 rev.data[3]=2;
 assert(cb_can_ring_push(&r.rx.can,(cb_can_event){rev,421}));
 cb_irq_runtime_step(&r,&io,0,421);
 assert(!r.app.link.reverse.active && r.app.link.reverse.since==421);
 cb_irq_runtime_step(&r,&io,0,921);
 assert(!r.app.reverse_seen && !r.app.link.reverse.pending);
 assert(cb_can_ring_push(&r.rx.can,(cb_can_event){rev,1000}));
 cb_irq_runtime_step(&r,&io,0,1000);
 assert(cb_can_ring_push(&r.rx.can,(cb_can_event){rev,1400}));
 cb_irq_runtime_step(&r,&io,0,1400);
 assert(r.app.link.reverse.active);
 assert(cb_can_ring_push(&r.rx.can,(cb_can_event){f,1401}));
 rf0=16;
 cb_irq_runtime_step(&r,&io,0,1401);
 assert(!rf0&&r.app.can.overruns==1);
 assert(!r.app.link.reverse.active&&!r.app.reverse_seen);
 assert(!r.app.vehicle.turns.valid);
 for(unsigned i=0;i<CB_SAMPLE_COUNT;++i)assert(!r.app.samples.slots[i].valid);
 cb_can_event event;
 assert(!cb_can_ring_pop(&r.rx.can,&event));
 r.app.gate=(cb_tx_gate){.qualified=true,.active=true};
 esr=CB_CAN_BUS_OFF;
 cb_irq_runtime_step(&r,&io,0,1402);
 assert(r.app.can.bus_off&&!cb_tx_allowed(&r.app.gate));
 esr=0;
 assert(cb_can_ring_push(&r.rx.can,(cb_can_event){rev,1403}));
 cb_irq_runtime_step(&r,&io,0,1403);
 assert(r.app.can.bus_off&&!r.app.reverse_seen&&!cb_tx_allowed(&r.app.gate));
 cb_irq_runtime update={0};
 const uint8_t entry[]={0xd9,0x46,0x8c,0xee};
 update.app.link.ready=true;
 for(unsigned i=0;i<sizeof entry;++i)assert(cb_uart_ring_push(&update.rx.uart,entry[i]));
 cb_irq_runtime_step(&update,&io,0,1);
 assert(!update.iap_requested);
 update=(cb_irq_runtime){0};
 for(unsigned i=0;i<sizeof entry;++i)assert(cb_uart_ring_push(&update.rx.uart,entry[i]));
 cb_irq_runtime_step(&update,&io,0,2);
 assert(update.iap_requested);
 update=(cb_irq_runtime){0};
 cb_uart_session_reset(&update);
 for(unsigned i=0;i<sizeof entry;++i)assert(cb_uart_ring_push(&update.rx.uart,entry[i]));
 cb_irq_runtime_step(&update,&io,0,3);
 assert(update.iap_requested);
 printf("IRQ runtime host size: %zu bytes\n",sizeof r);
 return 0;
}
