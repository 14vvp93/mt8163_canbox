#ifndef CB_BOARD_START_H
#define CB_BOARD_START_H
#include "clock_start.h"
#include "reset_start.h"
#include "analog_start.h"
#include "peripheral_start.h"
/* Global IRQ masked, external interfaces isolated, oscillator qualified.
 * Failure is terminal for this startup attempt; do not enter runtime. */
static inline bool cb_board_start_filtered(cb_adc_init *adc,const cb_mmio *io,bool qualified,unsigned budget,bool samples_only){
 if(!qualified||!budget||adc->phase!=CB_ADC_INIT_IDLE)return false;
 if(!cb_clock_start(io,true,budget)||!cb_reset_start(io,true)||
    !cb_bus_pins(io,true)||!cb_analog_start(adc,io,true,0))return false;
 if(cb_peripheral_start_filtered(io,true,budget,samples_only))return true;
 /* ADC was powered before peripheral startup failed. */
 cb_update(io,CB_ADC_BASE+CB_ADC_CTRL2,CB_ADC_ON|CB_ADC_START,0);
 adc->phase=CB_ADC_INIT_FAULT;
 return false;
}
static inline bool cb_board_start(cb_adc_init *adc,const cb_mmio *io,bool qualified,unsigned budget){
 return cb_board_start_filtered(adc,io,qualified,budget,false);
}
#endif
