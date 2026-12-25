#ifndef CB_SETTINGS_LOG_H
#define CB_SETTINGS_LOG_H
#include "settings.h"
#include "flash_layout.h"
enum { CB_SETTINGS_SLOTS=(CB_BOOT_META_BASE-CB_SETTINGS_BASE)/CB_SETTINGS_SIZE };
typedef bool (*cb_settings_read_fn)(void *,uint32_t,uint8_t *,unsigned);
typedef struct { uint16_t next; bool found,full; } cb_settings_scan;
/* Append-only scan. Invalid or partially programmed slots are never reused.
 * No erase or program operation is exposed. */
static inline bool cb_settings_load(cb_settings_read_fn read,void *ctx,cb_reverse *r,cb_settings_scan *result){
 cb_reverse candidate=*r;
 cb_settings_scan scan={0};
 for(unsigned i=0;i<CB_SETTINGS_SLOTS;++i){
  uint8_t bytes[CB_SETTINGS_SIZE];
  if(!read(ctx,CB_SETTINGS_BASE+i*CB_SETTINGS_SIZE,bytes,sizeof bytes))return false;
  bool erased=true;
  for(unsigned j=0;j<sizeof bytes;++j)if(bytes[j]!=255)erased=false;
  if(!erased){
   scan.next=(uint16_t)(i+1);
   if(cb_settings_decode(bytes,&candidate))scan.found=true;
  }
 }
 scan.full=scan.next==CB_SETTINGS_SLOTS;
 if(scan.found)*r=candidate;
 *result=scan;
 return true;
}
#endif
