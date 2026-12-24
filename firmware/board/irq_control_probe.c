#include "irq_step.h"
void cb_irq_control_probe(cb_irq_runtime *r,const cb_mmio *io,uint32_t base) {
 cb_board_irq_step(r,io,base,base,0);
}
