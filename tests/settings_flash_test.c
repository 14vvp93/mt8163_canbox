#include "settings_flash.h"
#include <assert.h>
typedef struct {uint32_t ctrl,word,status;unsigned writes,keys;bool stall;} mock;
static uint32_t rd(void *ctx,uint32_t a){
 mock *m=ctx;
 if(a==CB_F_CTRL)return m->ctrl;
 if(a==CB_F_STS)return m->status;
 assert(a==CB_SETTINGS_BASE);return m->word;
}
static void wr(void *ctx,uint32_t a,uint32_t v){
 mock *m=ctx;++m->writes;
 if(a==CB_F_KEY){if(++m->keys==2)m->ctrl&=~CB_F_LOCK;}
 else if(a==CB_F_CTRL)m->ctrl=v;
 else if(a==CB_F_STS)m->status&=~v;
 else {assert(a==CB_SETTINGS_BASE && (m->ctrl&CB_F_PG));m->word=v;if(m->stall)m->status=CB_F_BUSY;}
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
 return 0;
}
