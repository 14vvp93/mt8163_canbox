#ifndef CB_APP_RUNTIME_H
#define CB_APP_RUNTIME_H
#include "irq_step.h"
#include "steering_service.h"
typedef struct {
 cb_irq_runtime irq;
 cb_steering_service steering;
 cb_display_service display;
} cb_app_runtime;
/* Foreground owner; board startup must separately qualify and enable hardware.
 * Zero-initialized state does not start ADC or enable CAN transmission. */
static inline void cb_app_step(cb_app_runtime *r,const cb_mmio *io,uint32_t can_base,uint32_t uart_base,uint32_t adc_base,uint32_t now){
 cb_steering_step(&r->steering,&r->irq.app.keys,&r->display,io,adc_base,now);
 cb_board_irq_step(&r->irq,io,can_base,uart_base,now);
 cb_display_step(&r->display,io,can_base,&r->irq.app.gate,now);
}
#endif
