#ifndef CB_BOARD_H
#define CB_BOARD_H
#include <stdint.h>
/* Observed addresses only. No peripheral initialization or output writes. */
#include "../storage/flash_layout.h"
#define CB_FLASH_BYTES (CB_FLASH_END-CB_FLASH_BASE)
#define CB_STOCK_APP_SP UINT32_C(0x200026a8)
#define CB_RCC_BASE UINT32_C(0x40021000)
#define CB_GPIOA_BASE UINT32_C(0x40010800)
#define CB_GPIOB_BASE UINT32_C(0x40010c00)
#define CB_GPIOC_BASE UINT32_C(0x40011000)
#define CB_CAN_BASE UINT32_C(0x40006400)
#define CB_USART1_BASE UINT32_C(0x40013800)
enum { CB_UART_TX_PIN=9, CB_UART_RX_PIN=10, CB_UART_AF=4,
       CB_CAN_RX_PIN=11, CB_CAN_TX_PIN=12, CB_CAN_AF=1 };
#endif
