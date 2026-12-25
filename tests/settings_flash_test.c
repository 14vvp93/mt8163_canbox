#include "settings_flash.h"
#include <assert.h>
typedef struct {uint32_t ctrl,word,status,addr;unsigned writes,keys;uint32_t erase_addr;bool stall;} mock;
static uint32_t rd(void *ctx,uint32_t a){
 mock *m=ctx;
 if(a==CB_F_CTRL)return m->ctrl;
 if(a==CB_F_STS)return m->status;
 if(m->addr==CB_BOOT_META_BASE&&a>m->addr&&a<CB_FLASH_END)return UINT32_MAX;
 assert(a==(m->addr?m->addr:CB_SETTINGS_BASE));return m->word;
}
static void wr(void *ctx,uint32_t a,uint32_t v){
 mock *m=ctx;++m->writes;
 if(a==CB_F_KEY){if(++m->keys%2==0)m->ctrl&=~CB_F_LOCK;}
 else if(a==CB_F_CTRL){m->ctrl=v;if((v&0x42u)==0x42u){assert(m->erase_addr==CB_BOOT_META_BASE);m->word=UINT32_MAX;}}
 else if(a==0x40022014u)m->erase_addr=v;
 else if(a==CB_F_STS)m->status&=~v;
 else {assert(a==(m->addr?m->addr:CB_SETTINGS_BASE) && (m->ctrl&CB_F_PG));m->word=v;if(m->stall)m->status=CB_F_BUSY;}
}
int main(void){
 mock m={.ctrl=CB_F_LOCK,.word=UINT32_MAX};cb_mmio io={&m,rd,wr};
 cb_settings_flash f={.io=&io,.budget=3};
 assert(!cb_settings_flash_word(&f,CB_SETTINGS_BASE,1)&&!m.writes);
 f.qualified=true;
 assert(!cb_settings_flash_word(&f,CB_BOOT_META_BASE,1)&&!m.writes);
 assert(cb_settings_flash_word(&f,CB_SETTINGS_BASE,1)&&m.ctrl==CB_F_LOCK);
 assert(!cb_settings_flash_word(&f,CB_SETTINGS_BASE,2));
 m=(mock){.ctrl=CB_F_LOCK,.word=UINT32_MAX,.stall=true};
 assert(!cb_settings_flash_word(&f,CB_SETTINGS_BASE,1)&&f.fault);
 unsigned n=m.writes;
 assert(!cb_settings_flash_word(&f,CB_SETTINGS_BASE,2)&&m.writes==n);
 m=(mock){.ctrl=CB_F_LOCK,.word=UINT32_MAX,.addr=CB_BOOT_META_BASE};
 f.fault=false;f.qualified=false;
 assert(!cb_iap_marker_write(&f)&&!m.writes);
 f.qualified=true;
 assert(cb_iap_marker_write(&f)&&m.word==0x61u&&m.ctrl==CB_F_LOCK);
 n=m.writes;
 assert(cb_iap_marker_write(&f)&&m.writes==n);
 m.word=0;
 assert(cb_iap_marker_read(&io)==CB_IAP_MARKER_COMPLETED);
 assert(!cb_iap_marker_write(&f)&&m.writes==n);
 m.word=6;
 assert(cb_iap_marker_read(&io)==CB_IAP_MARKER_UNKNOWN);
 assert(!cb_iap_marker_write(&f)&&m.writes==n);
 m.word=0;
 assert(!cb_iap_marker_erase(&f,false)&&m.writes==n);
 assert(cb_iap_marker_erase(&f,true)&&m.word==UINT32_MAX);
 assert(cb_iap_marker_write(&f)&&m.word==0x61u);
 return 0;
}
