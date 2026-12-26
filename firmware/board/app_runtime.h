#ifndef CB_APP_RUNTIME_H
#define CB_APP_RUNTIME_H
#include "irq_step.h"
#include "steering_service.h"
#include "wwdg.h"
#include "watchdog.h"
typedef struct {
 cb_irq_runtime irq;
 cb_steering_service steering;
 cb_display_service display;
 cb_health health;
 bool watchdog_active;
} cb_app_runtime;
/* Start only after qualified board startup, with a running tick. */
static inline bool cb_app_watchdog_start(cb_app_runtime *r,const cb_mmio *io,bool qualified,uint32_t now){
 if(r->health.fault||r->watchdog_active||!cb_wwdg_start(io,qualified))return false;
 r->health=(cb_health){.last=now};
 r->watchdog_active=true;
 return true;
}
static inline bool cb_app_watchdog_feed(void *ctx){
 uint32_t mask=cb_irq_save();
 bool fed=cb_wwdg_feed((const cb_mmio *)ctx,true);
 cb_irq_restore(mask);
 return fed;
}
static inline void cb_app_fault_stop(cb_app_runtime *r,const cb_mmio *io,uint32_t can_base){
 cb_health_fault(&r->health);
 r->irq.app.reverse_seen=false;
 (void)cb_reverse_step(&r->irq.app.link.reverse,0,false,false);
 cb_display_stop(&r->display,io,can_base,&r->irq.app.gate);
}
static inline bool cb_app_clock_guard(cb_app_runtime *r,const cb_mmio *io,uint32_t can_base){
 if(r->health.fault)return false;
 if(cb_clock_stock_ready(io,CB_RCC_BASE))return true;
 cb_app_fault_stop(r,io,can_base);
 return false;
}
/* Foreground owner; board startup must separately qualify and enable hardware.
 * Zero-initialized state does not start ADC or enable CAN transmission. */
static inline void cb_app_step(cb_app_runtime *r,const cb_mmio *io,uint32_t can_base,uint32_t uart_base,uint32_t adc_base,uint32_t now){
 if(!cb_app_clock_guard(r,io,can_base))return;
 if(r->watchdog_active){
  if((uint32_t)(now-r->health.last)>CB_HEALTH_MAX_MS){
   cb_app_fault_stop(r,io,can_base);return;
  }
  r->health.seen=CB_HEALTH_CLOCK;
 }
 cb_steering_step(&r->steering,&r->irq.app.keys,&r->display,io,adc_base,now);
 cb_board_irq_step(&r->irq,io,can_base,uart_base,now);
 if(r->irq.iap_requested)return;
 cb_display_step(&r->display,io,can_base,&r->irq.app.gate,now);
 if(r->watchdog_active){
  cb_health_mark(&r->health,CB_HEALTH_CAN|CB_HEALTH_UART|CB_HEALTH_LOOP);
  (void)cb_watchdog_service(&r->health,now,cb_app_watchdog_feed,(void *)io);
  if(r->health.fault)cb_app_fault_stop(r,io,can_base);
 }
}
#endif
