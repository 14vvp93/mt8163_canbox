#ifndef CB_ANALOG_START_H
#define CB_ANALOG_START_H
#include "board.h"
#include "adc_init.h"
#define CB_ADC_BASE UINT32_C(0x40020800)
/* Requires qualified GPIOA and ADC clocks and peripheral reset.
 * Only PA3 is configured; no unrelated GPIO or output writes. */
static inline bool cb_analog_start(cb_adc_init *s,const cb_mmio *io,bool clocks_ready,uint32_t now){
 if(!clocks_ready||s->phase!=CB_ADC_INIT_IDLE)return false;
 cb_update(io,CB_GPIOA_BASE+0x0c,3u<<6,0);
 cb_update(io,CB_GPIOA_BASE,3u<<6,3u<<6);
 if((io->read(io->ctx,CB_GPIOA_BASE)&(3u<<6))!=(3u<<6)||
    (io->read(io->ctx,CB_GPIOA_BASE+0x0c)&(3u<<6)))return false;
 cb_update(io,CB_ADC_BASE+0x60,0x28u,0x28u);
 if((io->read(io->ctx,CB_ADC_BASE+0x60)&0x28u)!=0x28u)return false;
 return cb_adc_init_begin(s,io,CB_ADC_BASE,now);
}
#endif
