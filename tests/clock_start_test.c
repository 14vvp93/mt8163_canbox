#include "clock_start.h"
#include <assert.h>
static uint32_t reg[32];
static unsigned writes;
static uint32_t flash=0x80u;
static bool fail_flash;
static bool fail_hse;
static uint32_t rd(void *c,uint32_t a){(void)c;return a==CB_FLASH_ACR?flash:reg[(a-CB_RCC_BASE)/4];}
static void wr(void *c,uint32_t a,uint32_t v){
 (void)c;++writes;if(a==CB_FLASH_ACR){if(!fail_flash)flash=v;return;}unsigned n=(a-CB_RCC_BASE)/4;
 if(n==0){v&=~0x02020002u;if(v&1u)v|=2u;if((v&(1u<<16))&&!fail_hse)v|=1u<<17;if(v&(1u<<24))v|=1u<<25;}
 if(n==1)v=(v&~12u)|((v&3u)<<2);
 reg[n]=v;
}
int main(void){
 cb_mmio io={0,rd,wr};
 assert(!cb_clock_start(&io,false,8)&&!writes);
 assert(!cb_clock_start(&io,true,0)&&!writes);
 fail_hse=true;assert(!cb_clock_start(&io,true,8));
 assert(!(reg[0]&(1u<<24))&&!(reg[1]&3u));
 fail_hse=false;fail_flash=true;assert(!cb_clock_start(&io,true,8));
 assert(!(reg[0]&(1u<<24))&&!(reg[1]&3u));
 fail_flash=false;assert(cb_clock_start(&io,true,8));
 assert(cb_clock_stock_ready(&io,CB_RCC_BASE));
 assert(flash==0x81u);
 unsigned n=writes;assert(cb_clock_start(&io,true,8)&&writes==n);
 flash=0x80u;assert(!cb_clock_start(&io,true,8)&&writes==n);
 return 0;
}
