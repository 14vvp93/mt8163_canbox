#include "adc.h"
#include <assert.h>
static uint32_t regs[32];
static uint32_t rd(void *ctx,uint32_t a){(void)ctx;return regs[a/4];}
static void wr(void *ctx,uint32_t a,uint32_t v){(void)ctx;if(a==CB_ADC_STATUS)regs[0]&=v;else regs[a/4]=v;}
int main(void){
 cb_mmio io={0,rd,wr};cb_adc s={0};uint16_t v=0;
 regs[0]=2;regs[4]=0xffffffffu;
 assert(cb_adc_start(&s,&io,0,10));
 assert(!cb_adc_start(&s,&io,0,10));
 assert((regs[4]&(7u<<12))==(5u<<12));
 assert((regs[CB_ADC_SEQUENCE/4]&31u)==4);
 assert(cb_adc_poll(&s,&io,0,10,&v)==CB_ADC_WAIT);
 regs[0]=2;regs[CB_ADC_DATA/4]=2176;
 assert(cb_adc_poll(&s,&io,0,11,&v)==CB_ADC_READY&&v==2176);
 assert(!(regs[2]&CB_ADC_START));
 assert(cb_adc_start(&s,&io,0,UINT32_MAX));
 assert(cb_adc_poll(&s,&io,0,0,&v)==CB_ADC_WAIT);
 assert(cb_adc_poll(&s,&io,0,1,&v)==CB_ADC_FAULT);
 assert(!cb_adc_start(&s,&io,0,2));
 s=(cb_adc){0};assert(cb_adc_start(&s,&io,0,3));
 regs[0]=2;regs[CB_ADC_DATA/4]=4096;
 assert(cb_adc_poll(&s,&io,0,3,&v)==CB_ADC_FAULT);
 return 0;
}
