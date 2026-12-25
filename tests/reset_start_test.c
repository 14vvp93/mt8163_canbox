#include "board_start.h"
#include <assert.h>
static uint32_t rcc[32]={0x03030000u,0x00073c0fu};
static unsigned writes;
static uint32_t rd(void *c,uint32_t a){(void)c;assert(a>=CB_RCC_BASE&&a<CB_RCC_BASE+sizeof rcc);return rcc[(a-CB_RCC_BASE)/4];}
static void wr(void *c,uint32_t a,uint32_t v){(void)c;++writes;rcc[(a-CB_RCC_BASE)/4]=v;}
int main(void){
 cb_mmio io={0,rd,wr};cb_adc_init adc={0};
 assert(!cb_board_start(&adc,&io,false,10)&&!writes);
 assert(!cb_board_start_filtered(&adc,&io,false,10,true)&&!writes);
 assert(!cb_board_start_filtered(&adc,&io,true,0,true)&&!writes);
 assert(!cb_reset_start(&io,false)&&!writes);
 rcc[10]=4;rcc[11]=0x80000000u;
 assert(cb_reset_start(&io,true));
 assert(rcc[5]&CB_ADC_GATE);
 assert(rcc[3]==0&&rcc[4]==0&&rcc[10]==4);
 assert(rcc[11]==(0x80000000u|CB_ADC_CLOCK_VALUE));
 return 0;
}
