#include "settings_log.h"
#include <assert.h>
#include <string.h>
static uint8_t storage[2048];
static bool fail;
static bool read_slot(void *ctx,uint32_t addr,uint8_t *out,unsigned n){
 (void)ctx;
 if(fail || !cb_flash_settings_range(addr,n))return false;
 memcpy(out,storage+addr-CB_SETTINGS_BASE,n);return true;
}
int main(void){
 memset(storage,255,sizeof storage);
 cb_reverse r={0};cb_settings_scan s={0};
 assert(cb_settings_load(read_slot,0,&r,&s)&&!s.found&&s.next==0);
 assert(cb_settings_encode(storage,100));
 storage[8]=0;
 assert(cb_settings_encode(storage+16,700));
 storage[24]=0;
 assert(cb_settings_load(read_slot,0,&r,&s)&&s.found&&s.next==4&&r.delay_ms==700);
 storage[2047]=0;
 assert(cb_settings_load(read_slot,0,&r,&s)&&s.full&&r.delay_ms==700);
 fail=true;
 assert(!cb_settings_load(read_slot,0,&r,&s)&&s.full&&r.delay_ms==700);
 return 0;
}
