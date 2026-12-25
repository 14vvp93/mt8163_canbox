#ifndef CB_FLASH_LAYOUT_H
#define CB_FLASH_LAYOUT_H
#include <stdbool.h>
#include <stdint.h>
enum { CB_FLASH_BASE=0x08000000, CB_APP_BASE=0x08002800,
 CB_SETTINGS_BASE=0x0801f000, CB_BOOT_META_BASE=0x0801f800, CB_FLASH_END=0x08020000 };
/* Range policy only: no hardware write or erase authorization. */
static inline bool cb_flash_range(uint32_t addr,uint32_t len,uint32_t begin,uint32_t end){
 return len!=0 && addr>=begin && addr<end && len<=end-addr;
}
static inline bool cb_flash_app_range(uint32_t addr,uint32_t len){
 return cb_flash_range(addr,len,CB_APP_BASE,CB_SETTINGS_BASE);
}
static inline bool cb_flash_settings_range(uint32_t addr,uint32_t len){
 return cb_flash_range(addr,len,CB_SETTINGS_BASE,CB_BOOT_META_BASE);
}
#endif
