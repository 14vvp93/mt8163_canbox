#include "flash_layout.h"
#include <assert.h>
int main(void){
 assert(cb_flash_app_range(CB_APP_BASE,114u*1024u));
 assert(!cb_flash_app_range(CB_APP_BASE,114u*1024u+1));
 assert(!cb_flash_app_range(CB_APP_BASE-1,1));
 assert(!cb_flash_app_range(CB_APP_BASE,UINT32_MAX));
 assert(!cb_flash_app_range(CB_APP_BASE,0));
 assert(cb_flash_settings_range(CB_SETTINGS_BASE,2048));
 assert(!cb_flash_settings_range(CB_SETTINGS_BASE,2049));
 assert(!cb_flash_settings_range(CB_BOOT_META_BASE,1));
 assert(!cb_flash_settings_range(UINT32_MAX,2));
 return 0;
}
