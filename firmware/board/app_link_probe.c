#include "app_runtime.h"
#include "board.h"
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
/* Link-only: interrupts remain masked and no peripherals are activated. */
void cb_entry(void){
 for(;;){
  cb_app_step(&app,&io,CB_CAN_BASE,CB_USART1_BASE,0x40020800u,cb_ticks());
  __asm volatile("wfi");
 }
}
