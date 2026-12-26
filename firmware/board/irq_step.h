#ifndef CB_IRQ_STEP_H
#define CB_IRQ_STEP_H
#include "critical.h"
#include "uart_irq_control.h"
/* Foreground only. Hardware IRQ activation remains board-specific. */
static inline void cb_board_irq_step(cb_irq_runtime *r,const cb_mmio *io,uint32_t can_base,uint32_t uart_base,uint32_t now) {
 cb_irq_runtime_step(r,io,can_base,now);
 if(r->iap_requested)return;
 uint32_t mask=cb_irq_save();
 if(r->reset_pending) cb_uart_session_reset(r);
 cb_uart_tx_kick(io,uart_base,&r->tx);
 cb_irq_restore(mask);
}
#endif
