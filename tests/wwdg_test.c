#include "wwdg.h"
#include <assert.h>
static uint32_t ctrl,cfg,sts,gate;
static unsigned writes;
static uint32_t rd(void *c,uint32_t a){
 (void)c;
 switch(a){
 case CB_RCC_BASE:return 0x03030000u;
 case CB_RCC_BASE+4:return 0x00073c0fu;
 case CB_RCC_BASE+0x1c:return gate;
 case CB_WWDG_BASE:return ctrl;
 case CB_WWDG_BASE+4:return cfg;
 case CB_WWDG_BASE+8:return sts;
 default:assert(0);return 0;
 }
}
static void wr(void *c,uint32_t a,uint32_t v){
 (void)c;++writes;
 switch(a){
 case CB_RCC_BASE+0x1c:gate=v;break;
 case CB_WWDG_BASE:ctrl=v;break;
 case CB_WWDG_BASE+4:cfg=v;break;
 case CB_WWDG_BASE+8:sts=v;break;
 default:assert(0);
 }
}
int main(void){
 cb_mmio io={0,rd,wr};
 assert(!cb_wwdg_start(&io,false)&&!writes);
 assert(cb_wwdg_start(&io,true)&&cfg==0x1feu&&ctrl==254u);
 assert(!cb_wwdg_start(&io,true));
 unsigned n=writes;
 assert(!cb_wwdg_feed(&io,true)&&writes==n);
 ctrl=128u|100u;
 assert(!cb_wwdg_feed(&io,false)&&writes==n);
 assert(cb_wwdg_feed(&io,true)&&ctrl==254u);
 ctrl=128u|64u;n=writes;
 assert(!cb_wwdg_feed(&io,true)&&writes==n);
 ctrl=128u|65u;assert(cb_wwdg_feed(&io,true));
 return 0;
}
