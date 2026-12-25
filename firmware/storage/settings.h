#ifndef CB_SETTINGS_H
#define CB_SETTINGS_H
#include "../power/reverse.h"
enum { CB_SETTINGS_SIZE=8 };
static inline bool cb_settings_encode(uint8_t out[CB_SETTINGS_SIZE],uint16_t ms){
 if(ms>CB_REVERSE_MAX_MS||ms%CB_REVERSE_STEP_MS)return false;
 out[0]='C';out[1]='B';out[2]=1;out[3]=0;
 out[4]=(uint8_t)ms;out[5]=(uint8_t)(ms>>8);
 uint16_t crc=0xffff;
 for(unsigned i=0;i<6;++i){
  crc^=(uint16_t)out[i]<<8;
  for(unsigned j=0;j<8;++j)crc=(uint16_t)((crc<<1)^((crc&0x8000)?0x1021:0));
 }
 out[6]=(uint8_t)crc;out[7]=(uint8_t)(crc>>8);return true;
}
static inline bool cb_settings_decode(const uint8_t in[CB_SETTINGS_SIZE],cb_reverse *r){
 uint16_t ms=(uint16_t)(in[4]|((uint16_t)in[5]<<8));
 uint8_t expected[CB_SETTINGS_SIZE];
 if(!cb_settings_encode(expected,ms))return false;
 for(unsigned i=0;i<CB_SETTINGS_SIZE;++i)if(in[i]!=expected[i])return false;
 return cb_reverse_configure(r,ms);
}
#endif
