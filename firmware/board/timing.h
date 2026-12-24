#ifndef CB_TIMING_H
#define CB_TIMING_H
#include <stdint.h>
/* Nominal stock clock tree, conditional on successful HSE/PLL startup. */
enum { CB_HSE_HZ=24000000, CB_SYS_HZ=36000000, CB_APB1_HZ=18000000,
       CB_APB2_HZ=36000000, CB_TIM4_HZ=36000000, CB_CAN_BPS=125000,
       CB_UART_BPS=19200, CB_TIM4_PSC=359, CB_TIM4_ARR=99 };
#define CB_CAN_BTR UINT32_C(0x003c0007)
enum { CB_IRQ_TIM4=30, CB_IRQ_USART1=37, CB_IRQ_CAN_RX0_CANDIDATE=54,
       CB_IRQ_CAN_SCE_CANDIDATE=56 };
/* Oversampling 16. Zero means invalid or unrepresentable divider. */
static inline uint16_t cb_uart_divider(uint32_t clock, uint32_t baud) {
    if (!baud) return 0;
    uint32_t d=clock/baud;
    if (clock%baud >= baud/2 + baud%2) ++d;
    return d>=16 && d<=65535 ? (uint16_t)d : 0;
}
#endif
