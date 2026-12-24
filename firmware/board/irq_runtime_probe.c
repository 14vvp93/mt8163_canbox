#include "irq_runtime.h"
cb_irq_runtime cb_irq_probe_state;
void cb_irq_runtime_probe(const cb_mmio *io,uint32_t base,uint32_t now) {
 cb_irq_runtime_step(&cb_irq_probe_state,io,base,now);
}
