#ifndef CB_SYSTICK_H
#define CB_SYSTICK_H
#include <stdint.h>
#include <stdbool.h>
static inline bool cb_systick_reload(uint32_t hz,uint32_t *reload) {
    if(hz<1000 || hz%1000 || hz/1000>0x1000000u) return false;
    *reload=hz/1000-1; return true;
}
#endif
