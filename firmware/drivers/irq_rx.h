#ifndef CB_IRQ_RX_H
#define CB_IRQ_RX_H
#include "irq_queue.h"
#include "uart.h"
typedef struct {
 cb_can_ring can;
 cb_uart_ring uart;
 atomic_uint can_dropped,uart_dropped,can_invalid,uart_fault;
} cb_irq_rx;
static inline void cb_irq_can_receive(cb_irq_rx *r,const cb_mmio *io,uint32_t base,uint32_t now) {
 for(unsigned i=0;i<3;++i) {
  cb_can_frame f={0}; cb_can_rx s=cb_can_read(io,base,&f);
  if(s==CB_CAN_EMPTY) break;
  if(s==CB_CAN_INVALID) atomic_fetch_add_explicit(&r->can_invalid,1,memory_order_relaxed);
  else if(!cb_can_ring_push(&r->can,(cb_can_event){f,now})) atomic_fetch_add_explicit(&r->can_dropped,1,memory_order_relaxed);
 }
}
static inline void cb_irq_uart_receive(cb_irq_rx *r,const cb_mmio *io,uint32_t base) {
 uint8_t v; cb_uart_rx s=cb_uart_read(io,base,&v);
 if(s==CB_UART_FAULT) atomic_fetch_add_explicit(&r->uart_fault,1,memory_order_relaxed);
 else if(s==CB_UART_BYTE&&!cb_uart_ring_push(&r->uart,v))
  atomic_fetch_add_explicit(&r->uart_dropped,1,memory_order_relaxed);
}
#endif
