#ifndef CB_STEERING_ADC_H
#define CB_STEERING_ADC_H
#include "keys.h"
enum { CB_STEERING_ADC_CHANNEL=4, CB_STEERING_SAMPLE_MS=10 };
/* Recovered 12-bit selector-4 bins. 0xff denotes invalid sample. */
static inline uint8_t cb_steering_raw(uint16_t v) {
 if(v>4095)return 0xff;
 if(v>=3087||v<112)return 0;
 if(v>=2464)return 0x16;
 if(v>=1823)return 0x11;
 if(v>=1219)return 0x12;
 if(v>=752)return 0x13;
 if(v>=380)return 0x14;
 return 0x15;
}
static inline cb_key cb_steering_key(uint16_t v) {
 switch(cb_steering_raw(v)){
 case 0:return CB_KEY_NONE;
 case 0x11:return CB_KEY_MODE;
 case 0x12:return CB_KEY_PREV;
 case 0x13:return CB_KEY_NEXT;
 default:return CB_KEY_UNKNOWN;
 }
}
#endif
