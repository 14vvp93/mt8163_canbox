#include "critical.h"
#include "uart_irq_control.h"
void cb_irq_control_probe(cb_irq_runtime *r,const cb_mmio *io,uint32_t base) {
 uint32_t mask=cb_irq_save();
 cb_uart_tx_kick(io,base,&r->tx);
 cb_irq_restore(mask);
}
