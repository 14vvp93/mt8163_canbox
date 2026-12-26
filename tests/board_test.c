#include "board.h"
#include "timing.h"
#include "gpio.h"
#include <assert.h>
#include "../firmware/board/reverse_output.h"
typedef struct {uint32_t clock,mode,type,pull,latch;unsigned writes;bool reject;} output_mock;
static uint32_t output_read(void *ctx,uint32_t a){
 output_mock *m=ctx;
 switch(a){
 case CB_RCC_BASE+CB_RCC_APB2_ENABLE:return m->clock;
 case CB_GPIOB_BASE:return m->mode;
 case CB_GPIOB_BASE+4:return m->type;
 case CB_GPIOB_BASE+0x0c:return m->pull;
 default:assert(0);return 0;
 }
}
static void output_write(void *ctx,uint32_t a,uint32_t v){
 output_mock *m=ctx;++m->writes;
 switch(a){
 case CB_RCC_BASE+CB_RCC_APB2_ENABLE:if(!m->reject)m->clock=v;break;
 case CB_GPIOB_BASE:if((v&3u)==1u)assert(!m->latch);m->mode=v;break;
 case CB_GPIOB_BASE+4:m->type=v;break;
 case CB_GPIOB_BASE+0x0c:m->pull=v;break;
 case CB_GPIOB_BASE+0x18:assert(v==1u||v==(1u<<16));m->latch=v==1u;break;
 default:assert(0);
 }
}
static void test_output(void){
 output_mock m={.mode=0xffff,.type=0xffff,.pull=0xffff,.latch=1};
 cb_mmio io={&m,output_read,output_write};
 assert(!cb_reverse_output_start(&io,false)&&!m.writes);
 m.reject=true;assert(!cb_reverse_output_start(&io,true)&&m.writes==1);
 m.reject=false;assert(cb_reverse_output_start(&io,true));
 assert(m.mode==0xfffd&&m.type==0xfffe&&m.pull==0xfffc&&!m.latch);
 cb_reverse_output(&io,true);assert(m.latch);
 cb_reverse_output(&io,false);assert(!m.latch);
}
int main(void) {
    test_output();
    assert(CB_APP_BASE-CB_FLASH_BASE==10240);
    assert(CB_SYS_HZ==CB_HSE_HZ/2*3);
    assert(CB_APB1_HZ==CB_SYS_HZ/2);
    assert(CB_TIM4_HZ/(CB_TIM4_PSC+1)/(CB_TIM4_ARR+1)==1000);
    unsigned brp=(CB_CAN_BTR&1023)+1, bs1=((CB_CAN_BTR>>16)&15)+1, bs2=((CB_CAN_BTR>>20)&7)+1;
    assert(CB_APB1_HZ/(brp*(1+bs1+bs2))==CB_CAN_BPS);
    assert(cb_uart_divider(CB_APB2_HZ,CB_UART_BPS)==1875);
    assert(cb_uart_divider(36000000,115200)==313);
    assert(!cb_uart_divider(36000000,0));
    assert(!cb_uart_divider(1,1));
    assert(!cb_uart_divider(UINT32_MAX,1));
    assert(cb_gpio_field(0xffffffff,9,2,2)==0xfffbffff);
    assert(cb_gpio_field(0,1,4,4)==0x40);
    assert(cb_gpio_field(0,16,2,3)==0);
    return 0;
}
