#ifndef CB_STEERING_SERVICE_H
#define CB_STEERING_SERVICE_H
#include "adc_init.h"
#include "steering_adc.h"
#include "key_service.h"
#include "display_service.h"
typedef struct {
 cb_adc_init init;
 cb_adc adc;
 uint32_t last;
 bool sampled;
} cb_steering_service;
static inline void cb_steering_event(cb_key_service *keys,cb_display_service *display,cb_key_event e,uint32_t now){
 cb_key_service_event(keys,e);
 cb_display_event(display,e,now);
}
/* Board owner must qualify clock, pin and reset before beginning ADC init. */
static inline void cb_steering_step(cb_steering_service *s,cb_key_service *keys,cb_display_service *display,const cb_mmio *io,uint32_t base,uint32_t now){
 cb_steering_event(keys,display,cb_keys_expire(&keys->input,now),now);
 if(cb_adc_init_step(&s->init,io,base,now)!=CB_ADC_INIT_READY){
  cb_steering_event(keys,display,cb_keys_cancel(&keys->input),now);return;
 }
 uint16_t value=0;
 cb_adc_result result=cb_adc_poll(&s->adc,io,base,now,&value);
 if(result==CB_ADC_FAULT){
  cb_steering_event(keys,display,cb_keys_cancel(&keys->input),now);return;
 }
 if(result==CB_ADC_READY)
  cb_steering_event(keys,display,cb_keys_sample(&keys->input,cb_steering_key(value),now),now);
 if(!s->adc.pending&&(!s->sampled||(uint32_t)(now-s->last)>=CB_STEERING_SAMPLE_MS)){
  if(cb_adc_start(&s->adc,io,base,now)){s->last=now;s->sampled=true;}
 }
}
#endif
