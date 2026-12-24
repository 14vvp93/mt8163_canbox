#include "irq_rx.h"
void cb_irq_probe(cb_irq_rx *r,const cb_mmio *io,uint32_t base) {
 cb_irq_can_receive(r,io,base,0);
 cb_irq_uart_receive(r,io,base);
}
