#include "adc_init.h"
#include <assert.h>
static uint32_t regs[32];
static uint32_t rd(void *c,uint32_t a){(void)c;return regs[a/4];}
static void wr(void *c,uint32_t a,uint32_t v){(void)c;regs[a/4]=v;}
int main(void){
 cb_mmio io={0,rd,wr};cb_adc_init s={0};
 assert(cb_adc_init_begin(&s,&io,0,0));
 assert(!cb_adc_init_begin(&s,&io,0,0));
 assert(cb_adc_init_step(&s,&io,0,1)==CB_ADC_INIT_POWER);
 regs[CB_ADC_CTRL3/4]=CB_ADC_HW_READY;
 assert(cb_adc_init_step(&s,&io,0,2)==CB_ADC_INIT_CAL);
 assert(regs[2]&CB_ADC_CAL);
 regs[2]&=~CB_ADC_CAL;
 assert(cb_adc_init_step(&s,&io,0,3)==CB_ADC_INIT_CAL);
 regs[CB_ADC_CALFACT/4]=1;
 assert(cb_adc_init_step(&s,&io,0,4)==CB_ADC_INIT_READY);
 s=(cb_adc_init){0};regs[CB_ADC_CTRL3/4]=0;
 assert(cb_adc_init_begin(&s,&io,0,UINT32_MAX-9));
 assert(cb_adc_init_step(&s,&io,0,10)==CB_ADC_INIT_FAULT);
 assert(!(regs[2]&CB_ADC_ON));
 return 0;
}
