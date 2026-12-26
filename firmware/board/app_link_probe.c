#include "app_runtime.h"
#include "board.h"
#include "board_start.h"
#include "reverse_output.h"
#include "qualification.h"
#include "../storage/settings_log.h"
#include "../drivers/settings_flash.h"
/* Separate authorization: board startup alone cannot authorize flash writes. */
static volatile const bool iap_qualified=CB_IAP_QUALIFIED;
static volatile const bool can_tx_qualified=CB_CAN_TX_QUALIFIED;
static volatile const bool reverse_qualified=CB_REVERSE_QUALIFIED;
static volatile const bool iap_geometry_qualified=CB_IAP_GEOMETRY_QUALIFIED;
extern uint32_t cb_ticks(void);
static cb_app_runtime app;
static uint32_t read_reg(void *ctx,uint32_t addr){(void)ctx;return *(volatile uint32_t *)addr;}
static void write_reg(void *ctx,uint32_t addr,uint32_t value){(void)ctx;*(volatile uint32_t *)addr=value;}
static const cb_mmio io={0,read_reg,write_reg};
void USART1_IRQHandler(void){
 cb_irq_uart_receive(&app.irq.rx,&io,CB_USART1_BASE);
 cb_uart_tx_irq(&app.irq,&io,CB_USART1_BASE);
}
void CAN_RX0_IRQHandler(void){
 cb_irq_can_receive(&app.irq.rx,&io,CB_CAN_BASE,cb_ticks());
}
static bool read_settings(void *ctx,uint32_t addr,uint8_t *out,unsigned n){
 (void)ctx;
 if(!cb_flash_settings_range(addr,n))return false;
 for(unsigned i=0;i<n;++i)out[i]=*(const volatile uint8_t *)(addr+i);
 return true;
}
/* Stock flash prerequisite: enable HSI without changing SYSCLK. */
static bool iap_hsi_ready(void){
 if(!(read_reg(0,CB_RCC_BASE)&2u)){
  cb_update(&io,CB_RCC_BASE,1u,1u);
  for(unsigned n=0;n<1280u;++n)
   if(read_reg(0,CB_RCC_BASE)&2u)return true;
  return false;
 }
 return true;
}
/* Integration path is compiled but not authorized by the link probe. */
void cb_integrated_entry(bool qualified){
 if(!qualified)goto stop;
 cb_settings_scan scan;
 if(!cb_settings_load(read_settings,0,&app.irq.app.link.reverse,&scan))goto stop;
 if(!cb_board_start(&app.steering.init,&io,true,100000u))goto stop;
 if(can_tx_qualified){
  cb_update(&io,CB_CAN_BASE+CB_CAN_MCR,3u,1u);
  if(!cb_can_wait(&io,CB_CAN_BASE+CB_CAN_MSR,1u,true,100000u))goto can_fail;
  cb_update(&io,CB_CAN_BASE+CB_CAN_BTR_REG,CB_CAN_SILENT,0);
  if(read_reg(0,CB_CAN_BASE+CB_CAN_BTR_REG)!=CB_CAN_BTR)goto can_fail;
  cb_update(&io,CB_CAN_BASE+CB_CAN_MCR,1u,0);
  if(!cb_can_wait(&io,CB_CAN_BASE+CB_CAN_MSR,1u,false,100000u))goto can_fail;
  app.irq.app.gate=(cb_tx_gate){.qualified=true,.active=true};
  cb_trip_schedule_start(&app.display.schedule,cb_ticks());
 }
 if(reverse_qualified&&!cb_reverse_output_start(&io,true))goto can_fail;
 __asm volatile("cpsie i" ::: "memory");
 for(;;){
  cb_app_step(&app,&io,CB_CAN_BASE,CB_USART1_BASE,CB_ADC_BASE,cb_ticks());
  if(reverse_qualified)cb_reverse_output(&io,!app.health.fault&&!app.irq.iap_requested&&app.irq.app.link.reverse.active);
  if(app.irq.iap_requested&&!app.health.fault){
   cb_iap_marker_state marker=cb_iap_marker_read(&io);
   if(!iap_qualified||app.watchdog_active||
      (marker!=CB_IAP_MARKER_EMPTY&&marker!=CB_IAP_MARKER_READY&&
       !(marker==CB_IAP_MARKER_COMPLETED&&iap_geometry_qualified))){
    app.irq.iap_requested=false;
    app.irq.reset_pending=true;
   }
  }
  if(app.health.fault||app.irq.iap_requested){
   bool update=app.irq.iap_requested&&!app.health.fault&&!app.watchdog_active;
   __asm volatile("cpsid i" ::: "memory");
   cb_app_fault_stop(&app,&io,CB_CAN_BASE);
   cb_peripheral_stop(&io);
   cb_update(&io,CB_ADC_BASE+CB_ADC_CTRL2,CB_ADC_ON|CB_ADC_START,0);
   app.steering.init.phase=CB_ADC_INIT_FAULT;
   if(update&&iap_qualified&&iap_hsi_ready()){
    cb_settings_flash flash={.io=&io,.budget=0xb0000u,.qualified=true};
    bool prepared=cb_iap_marker_read(&io)!=CB_IAP_MARKER_COMPLETED||
                  cb_iap_marker_erase(&flash,iap_geometry_qualified);
    if(prepared&&cb_iap_marker_write(&flash)){
     __asm volatile("dsb" ::: "memory");
     write_reg(0,0xe000ed0cu,0x05fa0004u);
     __asm volatile("dsb" ::: "memory");
    }
   }
   goto stop;
  }
  __asm volatile("wfi");
 }
can_fail:
 cb_peripheral_stop(&io);
 cb_update(&io,CB_ADC_BASE+CB_ADC_CTRL2,CB_ADC_ON|CB_ADC_START,0);
stop:
 __asm volatile("cpsid i" ::: "memory");
 for(;;)__asm volatile("wfi");
}
/* Volatile false keeps the integration path in the ARM link check.
 * No deployment authorization exists in this image. */
static volatile const bool qualified=CB_BOARD_QUALIFIED;
void cb_entry(void){cb_integrated_entry(qualified);}
