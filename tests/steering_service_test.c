#include "steering_service.h"
#include <assert.h>
static uint32_t regs[32];
static uint32_t read_reg(void *ctx,uint32_t a){(void)ctx;return regs[a/4];}
static void write_reg(void *ctx,uint32_t a,uint32_t v){(void)ctx;regs[a/4]=v;}
int main(void){
 cb_mmio io={.read=read_reg,.write=write_reg};
 cb_steering_service s={0};cb_key_service k={0};cb_display_service d={0};
 cb_steering_step(&s,&k,&d,&io,0,0);assert(!s.adc.pending);
 s.init.phase=CB_ADC_INIT_READY;
 d.schedule.enabled=true;d.schedule.startup=2;
 for(uint32_t t=0;t<=120;t+=10){
  cb_steering_step(&s,&k,&d,&io,0,t);assert(s.adc.pending);
  regs[CB_ADC_STATUS/4]=CB_ADC_EOC;
  regs[CB_ADC_DATA/4]=t<=50?3500:2176;
  cb_steering_step(&s,&k,&d,&io,0,t+1);
 }
 assert(k.input.stable==CB_KEY_MODE&&d.control.held==CB_KEY_MODE);
 cb_steering_step(&s,&k,&d,&io,0,130);
 cb_steering_step(&s,&k,&d,&io,0,132);
 assert(s.adc.fault&&k.loss&&k.input.stable==CB_KEY_NONE);
 assert(d.control.held==CB_KEY_NONE&&d.pending==CB_TRIP_EXIT);
 return 0;
}
