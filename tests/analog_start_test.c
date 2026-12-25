#include "analog_start.h"
#include <assert.h>
static uint32_t gpio[16],adc[32];
static unsigned writes;
static uint32_t rd(void *ctx,uint32_t a){
 (void)ctx;
 if(a>=CB_ADC_BASE)return adc[(a-CB_ADC_BASE)/4];
 return gpio[(a-CB_GPIOA_BASE)/4];
}
static void wr(void *ctx,uint32_t a,uint32_t v){
 (void)ctx;++writes;
 if(a>=CB_ADC_BASE)adc[(a-CB_ADC_BASE)/4]=v;
 else gpio[(a-CB_GPIOA_BASE)/4]=v;
}
int main(void){
 cb_mmio io={0,rd,wr};cb_adc_init s={0};
 assert(!cb_analog_start(&s,&io,false,0)&&!writes);
 gpio[0]=0x55555555u;gpio[3]=0xffffffffu;
 assert(cb_analog_start(&s,&io,true,10));
 assert(gpio[0]==((0x55555555u&~(3u<<6))|(3u<<6)));
 assert(gpio[3]==(0xffffffffu&~(3u<<6)));
 assert(adc[0x60/4]==0x28u&&s.phase==CB_ADC_INIT_POWER);
 unsigned n=writes;assert(!cb_analog_start(&s,&io,true,11)&&writes==n);
 return 0;
}
