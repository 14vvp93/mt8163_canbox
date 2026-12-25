#include "peripheral_start.h"
#include <assert.h>
static unsigned writes;
static bool bad_brr;
static uint32_t can[160],uart[8],ctrl=0x03030000u,cfg=0x00073c0fu;
static uint32_t rd(void *c,uint32_t a){
 (void)c;
 if(a==CB_RCC_BASE)return ctrl;
 if(a==CB_RCC_BASE+4)return cfg;
 if(a>=CB_CAN_BASE&&a<CB_CAN_BASE+sizeof can)return can[(a-CB_CAN_BASE)/4];
 if(bad_brr&&a==CB_USART1_BASE+CB_UART_BRR)return 0;
 if(a>=CB_USART1_BASE&&a<CB_USART1_BASE+sizeof uart)return uart[(a-CB_USART1_BASE)/4];
 return 0;
}
static void wr(void *c,uint32_t a,uint32_t v){
 (void)c;++writes;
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
 return 0;
}
