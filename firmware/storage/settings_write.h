#ifndef CB_SETTINGS_WRITE_H
#define CB_SETTINGS_WRITE_H
#include "settings_log.h"
typedef bool (*cb_settings_word_fn)(void *,uint32_t,uint32_t);
typedef enum { CB_SAVE_OK, CB_SAVE_BLOCKED, CB_SAVE_FULL, CB_SAVE_IO, CB_SAVE_INVALID } cb_save_result;
/* Offline, qualified backend only. Never erases or overwrites a slot. */
static inline cb_save_result cb_settings_save(cb_settings_read_fn read,cb_settings_word_fn program,void *ctx,bool qualified,uint16_t ms){
 if(!qualified||!read||!program)return CB_SAVE_BLOCKED;
 uint8_t bytes[CB_SETTINGS_SIZE],check[CB_SETTINGS_SIZE];
 if(!cb_settings_encode(bytes,ms))return CB_SAVE_INVALID;
 cb_reverse old={0};cb_settings_scan scan;
 if(!cb_settings_load(read,ctx,&old,&scan))return CB_SAVE_IO;
 if(scan.found&&old.delay_ms==ms)return CB_SAVE_OK;
 if(scan.full)return CB_SAVE_FULL;
 uint32_t addr=CB_SETTINGS_BASE+scan.next*CB_SETTINGS_SIZE;
 if(!cb_flash_settings_range(addr,sizeof bytes)||!read(ctx,addr,check,sizeof check))return CB_SAVE_IO;
 for(unsigned i=0;i<sizeof check;++i)if(check[i]!=255)return CB_SAVE_IO;
 for(unsigned i=0;i<sizeof bytes;i+=4){
  uint32_t word=0;
  for(unsigned j=0;j<4;++j)word|=(uint32_t)bytes[i+j]<<(8*j);
  if(!program(ctx,addr+i,word))return CB_SAVE_IO;
  if(!read(ctx,addr+i,check+i,4))return CB_SAVE_IO;
  for(unsigned j=0;j<4;++j)if(check[i+j]!=bytes[i+j])return CB_SAVE_IO;
 }
 return CB_SAVE_OK;
}
#endif
