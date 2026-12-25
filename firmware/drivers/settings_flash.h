#ifndef CB_SETTINGS_FLASH_H
#define CB_SETTINGS_FLASH_H
#include "mmio.h"
#include "../storage/flash_layout.h"
enum { CB_F_KEY=0x40022004, CB_F_STS=0x4002200c, CB_F_CTRL=0x40022010,
 CB_F_BUSY=1, CB_F_ERRORS=0x5c, CB_F_CLEAR=0x7c, CB_F_LOCK=0x80, CB_F_PG=1 };
typedef struct { const cb_mmio *io; unsigned budget; bool qualified,fault; } cb_settings_flash;
/* Offline only. Caller must qualify supply, timing, interrupt and watchdog isolation.
 * A busy timeout is terminal; do not attempt another operation or resume runtime. */
static inline bool cb_flash_program_checked(void *ctx,uint32_t addr,uint32_t word,bool allowed){
 cb_settings_flash *f=ctx;
 if(!f->qualified||f->fault||!f->budget||addr%4||!allowed)return false;
 const cb_mmio *io=f->io;
 uint32_t ctrl=io->read(io->ctx,CB_F_CTRL);
 if((io->read(io->ctx,CB_F_STS)&CB_F_BUSY)||!(ctrl&CB_F_LOCK)||(ctrl&0x77)||
    io->read(io->ctx,addr)!=UINT32_MAX)return false;
 io->write(io->ctx,CB_F_KEY,0x45670123);
 io->write(io->ctx,CB_F_KEY,0xcdef89ab);
 if(io->read(io->ctx,CB_F_CTRL)&CB_F_LOCK){f->fault=true;return false;}
 io->write(io->ctx,CB_F_STS,CB_F_CLEAR);
 io->write(io->ctx,CB_F_CTRL,(ctrl&~CB_F_LOCK)|CB_F_PG);
 io->write(io->ctx,addr,word);
 unsigned n=f->budget;
 uint32_t status;
 do {status=io->read(io->ctx,CB_F_STS);} while((status&CB_F_BUSY)&&--n);
 if(status&CB_F_BUSY){f->fault=true;return false;}
 io->write(io->ctx,CB_F_CTRL,ctrl);
 if((status&CB_F_ERRORS)||!(io->read(io->ctx,CB_F_CTRL)&CB_F_LOCK)||
    io->read(io->ctx,addr)!=word){f->fault=true;return false;}
 return true;
}
static inline bool cb_settings_flash_word(void *ctx,uint32_t addr,uint32_t word){
 return cb_flash_program_checked(ctx,addr,word,cb_flash_settings_range(addr,4));
}
typedef enum { CB_IAP_MARKER_EMPTY, CB_IAP_MARKER_READY,
 CB_IAP_MARKER_COMPLETED, CB_IAP_MARKER_UNKNOWN } cb_iap_marker_state;
static inline cb_iap_marker_state cb_iap_marker_read(const cb_mmio *io){
 uint32_t word=io->read(io->ctx,CB_BOOT_META_BASE);
 if(word==UINT32_MAX)return CB_IAP_MARKER_EMPTY;
 if(word==0x61u)return CB_IAP_MARKER_READY;
 if(word==0)return CB_IAP_MARKER_COMPLETED;
 return CB_IAP_MARKER_UNKNOWN;
}
/* N32 candidate page erase. Only the reserved final 2 KiB may be erased.
 * Physical page geometry and supply must be independently qualified. */
static inline bool cb_iap_marker_erase(cb_settings_flash *f,bool geometry_qualified){
 if(!geometry_qualified||!f->qualified||f->fault||!f->budget)return false;
 const cb_mmio *io=f->io;
 if(cb_iap_marker_read(io)!=CB_IAP_MARKER_COMPLETED)return false;
 uint32_t ctrl=io->read(io->ctx,CB_F_CTRL);
 if((io->read(io->ctx,CB_F_STS)&CB_F_BUSY)||!(ctrl&CB_F_LOCK)||(ctrl&0x77u))return false;
 io->write(io->ctx,CB_F_KEY,0x45670123);
 io->write(io->ctx,CB_F_KEY,0xcdef89ab);
 if(io->read(io->ctx,CB_F_CTRL)&CB_F_LOCK){f->fault=true;return false;}
 io->write(io->ctx,CB_F_STS,CB_F_CLEAR);
 io->write(io->ctx,CB_F_CTRL,(ctrl&~CB_F_LOCK)|2u);
 io->write(io->ctx,0x40022014u,CB_BOOT_META_BASE);
 io->write(io->ctx,CB_F_CTRL,(ctrl&~CB_F_LOCK)|2u|0x40u);
 unsigned n=f->budget;
 uint32_t status;
 do{status=io->read(io->ctx,CB_F_STS);}while((status&CB_F_BUSY)&&--n);
 if(status&CB_F_BUSY){f->fault=true;return false;}
 io->write(io->ctx,CB_F_CTRL,ctrl);
 if((status&CB_F_ERRORS)||!(io->read(io->ctx,CB_F_CTRL)&CB_F_LOCK)){
  f->fault=true;return false;
 }
 for(uint32_t a=CB_BOOT_META_BASE;a<CB_FLASH_END;a+=4)
  if(io->read(io->ctx,a)!=UINT32_MAX){f->fault=true;return false;}
 return true;
}
/* Stock IAP marker only; erase is a separate qualified operation. */
static inline bool cb_iap_marker_write(cb_settings_flash *f){
 if(!f->qualified||f->fault||!f->budget)return false;
 if(cb_iap_marker_read(f->io)==CB_IAP_MARKER_READY)
  return !(f->io->read(f->io->ctx,CB_F_STS)&(CB_F_BUSY|CB_F_ERRORS)) &&
         (f->io->read(f->io->ctx,CB_F_CTRL)&(CB_F_LOCK|0x77u))==CB_F_LOCK;
 return cb_flash_program_checked(f,CB_BOOT_META_BASE,0x61u,true);
}
#endif
