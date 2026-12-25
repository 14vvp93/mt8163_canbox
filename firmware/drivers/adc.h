#ifndef CB_ADC_H
#define CB_ADC_H
#include "mmio.h"
#include <stdbool.h>
enum { CB_ADC_STATUS=0, CB_ADC_CTRL2=8, CB_ADC_SAMPLE=0x10,
 CB_ADC_SEQUENCE=0x34, CB_ADC_DATA=0x4c, CB_ADC_EOC=2,
 CB_ADC_START=0x00500000, CB_ADC_TIMEOUT_MS=2 };
typedef enum { CB_ADC_IDLE, CB_ADC_WAIT, CB_ADC_READY, CB_ADC_FAULT } cb_adc_result;
typedef struct { uint32_t started; bool pending,fault; } cb_adc;
/* Caller owns a calibrated, enabled ADC with one regular conversion. */
static inline bool cb_adc_start(cb_adc *s,const cb_mmio *io,uint32_t base,uint32_t now) {
 if(s->pending||s->fault)return false;
 cb_update(io,base+CB_ADC_CTRL2,CB_ADC_START,0);
 cb_update(io,base+CB_ADC_SAMPLE,7u<<12,5u<<12);
 cb_update(io,base+CB_ADC_SEQUENCE,31u,4u);
 io->write(io->ctx,base+CB_ADC_STATUS,0x7fu&~0x12u);
 cb_update(io,base+CB_ADC_CTRL2,CB_ADC_START,CB_ADC_START);
 s->started=now;s->pending=true;return true;
}
static inline cb_adc_result cb_adc_poll(cb_adc *s,const cb_mmio *io,uint32_t base,uint32_t now,uint16_t *sample) {
 if(s->fault)return CB_ADC_FAULT;
 if(!s->pending)return CB_ADC_IDLE;
 if((uint32_t)(now-s->started)>=CB_ADC_TIMEOUT_MS){
  cb_update(io,base+CB_ADC_CTRL2,CB_ADC_START,0);
  s->pending=false;s->fault=true;return CB_ADC_FAULT;
 }
 if(!(io->read(io->ctx,base+CB_ADC_STATUS)&CB_ADC_EOC))return CB_ADC_WAIT;
 uint32_t v=io->read(io->ctx,base+CB_ADC_DATA)&0xffffu;
 cb_update(io,base+CB_ADC_CTRL2,CB_ADC_START,0);
 io->write(io->ctx,base+CB_ADC_STATUS,0x7fu&~0x12u);
 s->pending=false;
 if(v>4095||!sample){s->fault=true;return CB_ADC_FAULT;}
 *sample=(uint16_t)v;return CB_ADC_READY;
}
#endif
