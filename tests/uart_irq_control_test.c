#include "uart_irq_control.h"
#include <assert.h>
typedef struct { uint32_t regs[4]; unsigned writes; } mock;
static uint32_t rd(void *c,uint32_t a) { return ((mock*)c)->regs[a/4]; }
static void wr(void *c,uint32_t a,uint32_t v) { mock *m=c;m->regs[a/4]=v;if(a==CB_UART_DAT) ++m->writes; }
int main(void) {
 cb_irq_runtime r={0}; mock m={0}; cb_mmio io={&m,rd,wr};
 m.regs[0]=CB_UART_TXE;
 cb_uart_tx_kick(&io,0,&r.tx); assert(!m.regs[3]);
 assert(cb_uart_ring_push(&r.tx,42));
 cb_uart_tx_kick(&io,0,&r.tx); assert(m.regs[3]&CB_UART_TXEIE);
 cb_uart_tx_irq(&r,&io,0); assert(m.regs[1]==42&&m.writes==1&&!m.regs[3]);
 assert(cb_uart_ring_push(&r.tx,99)); assert(cb_push(&r.app.link.tx,88));
 for(unsigned i=0;i<512;++i)assert(cb_uart_ring_push(&r.rx.uart,(uint8_t)i));
 assert(!cb_uart_ring_push(&r.rx.uart,1));
 r.app.link.ready=true; cb_uart_session_reset(&r);
 uint8_t v;
 assert(!cb_uart_ring_pop(&r.rx.uart,&v));
 assert(cb_uart_ring_push(&r.rx.uart,17));
 assert(cb_uart_ring_pop(&r.rx.uart,&v)&&v==17);
 assert(!r.app.link.ready&&!r.app.link.tx.count);
 cb_uart_tx_kick(&io,0,&r.tx); cb_uart_tx_irq(&r,&io,0);
 assert(m.regs[1]==0&&m.writes==2&&!m.regs[3]);
 return 0;
}
