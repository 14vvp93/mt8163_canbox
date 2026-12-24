#include "irq_rx.h"
#include <assert.h>
#include <limits.h>
int main(void) {
 cb_irq_rx r={0}; uint8_t v;
 atomic_store(&r.uart.head,UINT_MAX-10); atomic_store(&r.uart.tail,UINT_MAX-10);
 for(unsigned i=0;i<512;++i) assert(cb_uart_ring_push(&r.uart,(uint8_t)i));
 assert(!cb_uart_ring_push(&r.uart,0));
 for(unsigned i=0;i<512;++i) assert(cb_uart_ring_pop(&r.uart,&v)&&v==(uint8_t)i);
 assert(!cb_uart_ring_pop(&r.uart,&v));
 cb_can_event f={0},g;
 for(unsigned i=0;i<32;++i) { f.frame.id=i; assert(cb_can_ring_push(&r.can,f)); }
 assert(!cb_can_ring_push(&r.can,f));
 for(unsigned i=0;i<32;++i) assert(cb_can_ring_pop(&r.can,&g)&&g.frame.id==i);
 assert(!cb_can_ring_pop(&r.can,&g));
 return 0;
}
