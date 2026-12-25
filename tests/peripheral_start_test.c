#include "board_start.h"
#include "app_runtime.h"
#include <assert.h>
static unsigned writes;
static uint32_t rcc[32],gpio[32],adc[32];
static bool bad_brr;
static uint32_t can[160],uart[8],ctrl=0x03030000u,cfg=0x00073c0fu;
static uint32_t rd(void *c,uint32_t a){
 (void)c;
 if(a==CB_RCC_BASE)return ctrl;
 if(a==CB_RCC_BASE+4)return cfg;
 if(a==CB_FLASH_ACR)return 1;
 if(a>=CB_RCC_BASE&&a<CB_RCC_BASE+sizeof rcc)return rcc[(a-CB_RCC_BASE)/4];
 if(a>=CB_GPIOA_BASE&&a<CB_GPIOA_BASE+sizeof gpio)return gpio[(a-CB_GPIOA_BASE)/4];
 if(a>=CB_ADC_BASE&&a<CB_ADC_BASE+sizeof adc)return adc[(a-CB_ADC_BASE)/4];
 if(a>=CB_CAN_BASE&&a<CB_CAN_BASE+sizeof can)return can[(a-CB_CAN_BASE)/4];
 if(bad_brr&&a==CB_USART1_BASE+CB_UART_BRR)return 0;
 if(a>=CB_USART1_BASE&&a<CB_USART1_BASE+sizeof uart)return uart[(a-CB_USART1_BASE)/4];
 assert(!cb_app_watchdog_start(&app,&io,true,100));
 assert(app.health.fault&&!app.watchdog_active&&writes==before);
 return 0;
}
static void wr(void *c,uint32_t a,uint32_t v){
 (void)c;++writes;
 if(a>=CB_RCC_BASE&&a<CB_RCC_BASE+sizeof rcc)rcc[(a-CB_RCC_BASE)/4]=v;
 if(a>=CB_GPIOA_BASE&&a<CB_GPIOA_BASE+sizeof gpio)gpio[(a-CB_GPIOA_BASE)/4]=v;
 if(a>=CB_ADC_BASE&&a<CB_ADC_BASE+sizeof adc)adc[(a-CB_ADC_BASE)/4]=v;
 if(a>=CB_CAN_BASE&&a<CB_CAN_BASE+sizeof can){
  can[(a-CB_CAN_BASE)/4]=v;
  if(a==CB_CAN_BASE)can[1]=v&1u;
 }
 if(a>=CB_USART1_BASE&&a<CB_USART1_BASE+sizeof uart)uart[(a-CB_USART1_BASE)/4]=v;
}
int main(void){
 cb_mmio io={0,rd,wr};
 assert(!cb_peripheral_start(&io,false,10)&&!writes);
 cfg=0;assert(!cb_peripheral_start(&io,true,10)&&!writes);
 cfg=0x00073c0fu;
 assert(cb_peripheral_start(&io,true,10));
 assert(can[CB_CAN_BTR_REG/4]==(CB_CAN_BTR|CB_CAN_SILENT));
 assert(can[CB_CAN_IER/4]==CB_CAN_FIFO0_IRQ);
 assert(uart[CB_UART_BRR/4]==1875);
 assert(uart[3]==(CB_UART_ENABLE|CB_UART_RX_ENABLE|CB_UART_TX_ENABLE|CB_UART_RX_IRQ));
 bad_brr=true;
 assert(!cb_peripheral_start(&io,true,10));
 assert(uart[3]==0);
 assert(can[CB_CAN_IER/4]==0);
 assert((can[CB_CAN_MCR/4]&3u)==1u);
 cb_adc_init state={0};
 unsigned before=writes;
 assert(!cb_board_start(&state,&io,false,10)&&writes==before);
 assert(!cb_board_start(&state,&io,true,10));
 assert(state.phase==CB_ADC_INIT_FAULT);
 assert(!(adc[CB_ADC_CTRL2/4]&CB_ADC_ON));
 before=writes;
 assert(!cb_board_start(&state,&io,true,10)&&writes==before);
 state=(cb_adc_init){0};bad_brr=false;
 assert(cb_board_start(&state,&io,true,10));
 assert(state.phase==CB_ADC_INIT_POWER);
 assert(adc[CB_ADC_CTRL2/4]&CB_ADC_ON);
 cb_app_runtime app={0};
 app.irq.app.gate=(cb_tx_gate){.qualified=true,.active=true};
 app.irq.app.reverse_seen=true;
 app.irq.app.link.reverse.active=true;
 app.display.schedule.enabled=true;
 assert(cb_app_clock_guard(&app,&io,CB_CAN_BASE));
 cfg=0;
 assert(!cb_app_clock_guard(&app,&io,CB_CAN_BASE));
 assert(app.health.fault&&!cb_tx_allowed(&app.irq.app.gate));
 assert(!app.irq.app.reverse_seen&&!app.irq.app.link.reverse.active);
 assert(app.display.fault&&!app.display.schedule.enabled);
 cfg=0x00073c0fu;before=writes;
 assert(!cb_app_clock_guard(&app,&io,CB_CAN_BASE)&&writes==before);
 return 0;
}
