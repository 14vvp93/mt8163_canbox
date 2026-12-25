#ifndef CB_ADC_INIT_H
#define CB_ADC_INIT_H
#include "adc.h"
enum { CB_ADC_CTRL1=4, CB_ADC_RSEQ1=0x2c, CB_ADC_CALFACT=0x54,
 CB_ADC_CTRL3=0x58, CB_ADC_ON=1, CB_ADC_CAL=4, CB_ADC_HW_READY=0x20,
 CB_ADC_INIT_TIMEOUT=20 };
typedef enum { CB_ADC_INIT_IDLE, CB_ADC_INIT_POWER, CB_ADC_INIT_CAL,
 CB_ADC_INIT_READY, CB_ADC_INIT_FAULT } cb_adc_init_phase;
typedef struct { cb_adc_init_phase phase; uint32_t since; } cb_adc_init;
/* Requires board clock, analog pin and peripheral reset already qualified. */
static inline bool cb_adc_init_begin(cb_adc_init *s,const cb_mmio *io,uint32_t base,uint32_t now){
 if(s->phase!=CB_ADC_INIT_IDLE)return false;
 io->write(io->ctx,base+CB_ADC_CTRL1,0);
 io->write(io->ctx,base+CB_ADC_CTRL2,0x000e0000u);
 cb_update(io,base+CB_ADC_RSEQ1,15u<<20,0);
 cb_update(io,base+CB_ADC_CTRL2,CB_ADC_ON,CB_ADC_ON);
 s->phase=CB_ADC_INIT_POWER;s->since=now;return true;
}
static inline cb_adc_init_phase cb_adc_init_step(cb_adc_init *s,const cb_mmio *io,uint32_t base,uint32_t now){
 if(s->phase!=CB_ADC_INIT_POWER&&s->phase!=CB_ADC_INIT_CAL)return s->phase;
 if((uint32_t)(now-s->since)>=CB_ADC_INIT_TIMEOUT){
  cb_update(io,base+CB_ADC_CTRL2,CB_ADC_ON|CB_ADC_START,0);
  s->phase=CB_ADC_INIT_FAULT;return s->phase;
 }
 if(s->phase==CB_ADC_INIT_POWER){
  if(!(io->read(io->ctx,base+CB_ADC_CTRL3)&CB_ADC_HW_READY))return s->phase;
  if(!io->read(io->ctx,base+CB_ADC_CALFACT))
   cb_update(io,base+CB_ADC_CTRL2,CB_ADC_CAL,CB_ADC_CAL);
  s->phase=CB_ADC_INIT_CAL;s->since=now;
 }
 if(!(io->read(io->ctx,base+CB_ADC_CTRL2)&CB_ADC_CAL)&&
    io->read(io->ctx,base+CB_ADC_CALFACT))s->phase=CB_ADC_INIT_READY;
 return s->phase;
}
#endif
