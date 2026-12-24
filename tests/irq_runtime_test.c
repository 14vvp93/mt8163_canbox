#include "uart_irq_control.h"
#include <assert.h>
#include <stdio.h>
static uint32_t rd(void *c,uint32_t a) { (void)c;(void)a;return 0; }
static void wr(void *c,uint32_t a,uint32_t v) { (void)c;(void)a;(void)v; }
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
 printf("IRQ runtime host size: %zu bytes\n",sizeof r);
 return 0;
}
