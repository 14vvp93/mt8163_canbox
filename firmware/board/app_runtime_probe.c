#include "app_runtime.h"
static cb_app_runtime app;
void cb_app_runtime_probe(const cb_mmio *io,uint32_t can_base,uint32_t uart_base,uint32_t adc_base,uint32_t now){
 cb_app_step(&app,io,can_base,uart_base,adc_base,now);
}
