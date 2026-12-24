#include "board.h"
#include "timing.h"
#include "gpio.h"
#include <assert.h>
int main(void) {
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
