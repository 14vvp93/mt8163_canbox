#ifndef CB_UART_IRQ_CONTROL_H
#define CB_UART_IRQ_CONTROL_H
#include "irq_runtime.h"
/* Candidate USART control register. Foreground kick must mask this IRQ. */
enum { CB_UART_CTRL1=0x0c, CB_UART_TXEIE=1u<<7 };
static inline void cb_uart_tx_kick(const cb_mmio *io,uint32_t base,cb_uart_ring *q) {
 if(atomic_load_explicit(&q->head,memory_order_acquire)!=atomic_load_explicit(&q->tail,memory_order_relaxed))
  cb_update(io,base+CB_UART_CTRL1,CB_UART_TXEIE,CB_UART_TXEIE);
}
static inline void cb_uart_tx_irq(cb_irq_runtime *r,const cb_mmio *io,uint32_t base) {
 if(!(io->read(io->ctx,base+CB_UART_CTRL1)&CB_UART_TXEIE)) return;
 cb_irq_runtime_tx(r,io,base);
 if(atomic_load_explicit(&r->tx.head,memory_order_acquire)==atomic_load_explicit(&r->tx.tail,memory_order_relaxed))
  cb_update(io,base+CB_UART_CTRL1,CB_UART_TXEIE,0);
}
/* Both foreground and UART ISR excluded during reset. A delimiter terminates any partial frame. */
static inline void cb_uart_session_reset(cb_irq_runtime *r) {
 r->reset_pending=false;
 r->app.link.ready=false;
 r->app.link.rx.len=0; r->app.link.rx.discard=1;
 r->app.link.tx.head=0; r->app.link.tx.count=0;
 atomic_store_explicit(&r->rx.uart.tail,atomic_load_explicit(&r->rx.uart.head,memory_order_relaxed),memory_order_relaxed);
 atomic_store_explicit(&r->tx.tail,atomic_load_explicit(&r->tx.head,memory_order_relaxed),memory_order_relaxed);
 (void)cb_uart_ring_push(&r->tx,0);
}
#endif
