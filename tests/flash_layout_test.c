#include "flash_layout.h"
#include <assert.h>
int main(void){
 const uint32_t app_bytes=CB_SETTINGS_BASE-CB_APP_BASE;
 const uint32_t settings_bytes=CB_BOOT_META_BASE-CB_SETTINGS_BASE;
 assert(CB_FLASH_END-CB_FLASH_BASE==128u*1024u);
 assert(CB_APP_BASE-CB_FLASH_BASE==10u*1024u);
 assert(app_bytes==114u*1024u);
 assert(settings_bytes==2048u);
 assert(CB_FLASH_END-CB_BOOT_META_BASE==2048u);
 assert(cb_flash_app_range(CB_APP_BASE,app_bytes));
 assert(!cb_flash_app_range(CB_APP_BASE,app_bytes+1));
 assert(!cb_flash_app_range(CB_APP_BASE-1,1));
 assert(!cb_flash_app_range(CB_APP_BASE,UINT32_MAX));
 assert(!cb_flash_app_range(CB_APP_BASE,0));
 assert(cb_flash_app_range(CB_SETTINGS_BASE-1,1));
 assert(!cb_flash_app_range(CB_SETTINGS_BASE-1,2));
 assert(!cb_flash_app_range(CB_SETTINGS_BASE,1));
 assert(cb_flash_settings_range(CB_SETTINGS_BASE,settings_bytes));
 assert(!cb_flash_settings_range(CB_SETTINGS_BASE,settings_bytes+1));
 assert(!cb_flash_settings_range(CB_SETTINGS_BASE-1,1));
 assert(cb_flash_settings_range(CB_BOOT_META_BASE-1,1));
 assert(!cb_flash_settings_range(CB_BOOT_META_BASE-1,2));
 assert(!cb_flash_settings_range(CB_BOOT_META_BASE,1));
 assert(!cb_flash_settings_range(CB_SETTINGS_BASE,0));
 assert(!cb_flash_settings_range(UINT32_MAX,2));
 return 0;
}
