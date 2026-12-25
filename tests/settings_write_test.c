#include "settings_write.h"
#include <assert.h>
#include <string.h>
static uint8_t mem[2048];
static unsigned writes,limit;
static bool rd(void *ctx,uint32_t a,uint8_t *p,unsigned n){
 (void)ctx;if(!cb_flash_settings_range(a,n))return false;
 memcpy(p,mem+a-CB_SETTINGS_BASE,n);return true;
}
static bool wr(void *ctx,uint32_t a,uint32_t v){
 (void)ctx;if(writes==limit||!cb_flash_settings_range(a,4)||a%4)return false;
 for(unsigned i=0;i<4;++i)mem[a-CB_SETTINGS_BASE+i]&=(uint8_t)(v>>(8*i));
 ++writes;return true;
}
int main(void){
 memset(mem,255,sizeof mem);limit=2;
 assert(cb_settings_save(rd,wr,0,false,400)==CB_SAVE_BLOCKED&&!writes);
 assert(cb_settings_save(rd,wr,0,true,401)==CB_SAVE_INVALID&&!writes);
 assert(cb_settings_save(rd,wr,0,true,400)==CB_SAVE_OK&&writes==2);
 assert(cb_settings_save(rd,wr,0,true,400)==CB_SAVE_OK&&writes==2);
 limit=3;
 assert(cb_settings_save(rd,wr,0,true,500)==CB_SAVE_IO);
 cb_reverse r={0};cb_settings_scan s;
 assert(cb_settings_load(rd,0,&r,&s)&&r.delay_ms==400&&s.next==2);
 limit=5;
 assert(cb_settings_save(rd,wr,0,true,600)==CB_SAVE_OK);
 assert(cb_settings_load(rd,0,&r,&s)&&r.delay_ms==600&&s.next==3);
 mem[2047]=0;
 assert(cb_settings_save(rd,wr,0,true,700)==CB_SAVE_FULL);
 return 0;
}
