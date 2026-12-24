#include <stdint.h>
extern uint32_t cb_ticks(void);
volatile uint32_t cb_probe_value=1;
volatile uint32_t cb_probe_zero;
void cb_entry(void) {
    cb_probe_zero=cb_probe_value+cb_ticks();
    for(;;) __asm volatile("wfi");
}
