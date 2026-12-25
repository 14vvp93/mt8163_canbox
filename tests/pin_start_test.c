#include "pin_start.h"
#include <assert.h>
static uint32_t rcc[32]={0x03030000u,0x00073c0fu},gpio[16];
static unsigned writes;
static uint32_t rd(void *c,uint32_t a){(void)c;return a>=CB_RCC_BASE?rcc[(a-CB_RCC_BASE)/4]:gpio[(a-CB_GPIOA_BASE)/4];}
static void wr(void *c,uint32_t a,uint32_t v){(void)c;++writes;if(a>=CB_RCC_BASE)rcc[(a-CB_RCC_BASE)/4]=v;else gpio[(a-CB_GPIOA_BASE)/4]=v;}
int main(void){
 cb_mmio io={0,rd,wr};
 assert(!cb_bus_clocks(&io,false)&&!cb_bus_pins(&io,false)&&!writes);
 rcc[6]=0x80000000u;assert(cb_bus_clocks(&io,true));
 assert(rcc[6]==0x80004005u&&rcc[7]==(1u<<25));
 gpio[0]=0xffffffffu;gpio[9]=0xffffffffu;
 assert(cb_bus_pins(&io,true));
 assert((gpio[0]&0x03fc0000u)==((2u<<18)|(2u<<20)|(2u<<24)));
 assert((gpio[3]&0x03fc0000u)==(1u<<20));
 assert((gpio[9]&0xffff0u)==0x11440u);
 assert((gpio[0]&0x3ffffu)==0x3ffffu);
 return 0;
}
