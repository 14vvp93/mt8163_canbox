#include <stdint.h>
extern uint32_t __stack_top, __data_start, __data_end, __data_load, __bss_start, __bss_end;
extern void cb_entry(void);
static volatile uint32_t ticks;
uint32_t cb_ticks(void) { return ticks; }
void SysTick_Handler(void) { ++ticks; }
void Default_Handler(void) {
    __asm volatile("cpsid i" ::: "memory");
    for(;;) __asm volatile("wfi");
}
void Reset_Handler(void) {
    __asm volatile("cpsid i" ::: "memory");
    /* Stock IAP jumps to the application without a hardware reset.
     * Discard inherited SysTick and external interrupt enables/pending bits. */
    *(volatile uint32_t *)0xe000e010u=0;
    *(volatile uint32_t *)0xe000ed04u=(1u<<25)|(1u<<27);
    unsigned banks=(*(volatile uint32_t *)0xe000e004u&15u)+1u;
    for(unsigned i=0;i<banks;++i){
        ((volatile uint32_t *)0xe000e180u)[i]=UINT32_MAX;
        ((volatile uint32_t *)0xe000e280u)[i]=UINT32_MAX;
    }
    __asm volatile("dsb\nisb" ::: "memory");
    volatile uint32_t *dst=&__data_start;
    const uint32_t *src=&__data_load;
    while(dst<&__data_end) *dst++=*src++;
    for(dst=&__bss_start;dst<&__bss_end;) *dst++=0;
    *(volatile uint32_t *)0xe000ed08u=0x08002800u;
    __asm volatile("dsb\nisb" ::: "memory");
    cb_entry();
    Default_Handler();
}
void USART1_IRQHandler(void) __attribute__((weak,alias("Default_Handler")));
void CAN_RX0_IRQHandler(void) __attribute__((weak,alias("Default_Handler")));
typedef void (*handler)(void);
__attribute__((section(".vectors"),used))
const handler cb_vectors[128]={
    [0]=(handler)&__stack_top,[1]=Reset_Handler,
    [2 ... 6]=Default_Handler,[11]=Default_Handler,[12]=Default_Handler,
    [14]=Default_Handler,[15]=SysTick_Handler,[16 ... 52]=Default_Handler,[53]=USART1_IRQHandler,
    [54 ... 69]=Default_Handler,[70]=CAN_RX0_IRQHandler,[71 ... 127]=Default_Handler
};
