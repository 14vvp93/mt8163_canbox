#ifndef CB_IGNITION_H
#define CB_IGNITION_H
#include "state.h"
typedef enum { CB_POWER_UNKNOWN, CB_POWER_OFF, CB_POWER_ACC, CB_POWER_IGN } cb_power_state;
static inline cb_power_state cb_power_observe(const cb_signal *s,uint32_t now,uint32_t ttl){
 if(!cb_signal_fresh(s,now,ttl))return CB_POWER_UNKNOWN;
 switch(s->value){
 case 0:return CB_POWER_OFF;
 case 0x40:return CB_POWER_ACC;
 case 0x60:return CB_POWER_IGN;
 default:return CB_POWER_UNKNOWN;
 }
}
#endif
