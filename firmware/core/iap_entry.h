#ifndef CB_IAP_ENTRY_H
#define CB_IAP_ENTRY_H
#include <stdbool.h>
#include <stdint.h>
typedef struct { uint32_t last; uint8_t matched; } cb_iap_entry;
static inline bool cb_iap_byte(cb_iap_entry *s,uint8_t byte,uint32_t now){
 static const uint8_t entry[]={0xd9,0x46,0x8c,0xee};
 if(s->matched && (uint32_t)(now-s->last)>100u)s->matched=0;
 s->last=now;
 if(byte==entry[s->matched]){
  if(++s->matched==sizeof entry){s->matched=0;return true;}
 }else s->matched=byte==entry[0]?1:0;
 return false;
}
#endif
