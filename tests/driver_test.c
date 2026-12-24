#include "uart.h"
#include <assert.h>
typedef struct { uint32_t reg[4]; unsigned reads,writes; } mock;
static uint32_t rd(void *p,uint32_t a) { mock *m=p; ++m->reads; return m->reg[a/4]; }
static void wr(void *p,uint32_t a,uint32_t v) { mock *m=p; ++m->writes; m->reg[a/4]=v; }
int main(void) {
    mock m={0}; cb_mmio io={&m,rd,wr}; uint8_t b=0;
    assert(cb_uart_read(&io,0,&b)==CB_UART_EMPTY);
    assert(!cb_uart_write(&io,0,42)&&m.writes==0);
    m.reg[0]=CB_UART_RXNE; m.reg[1]=0x123;
    assert(cb_uart_read(&io,0,&b)==CB_UART_BYTE&&b==0x23);
    m.reg[0]=CB_UART_RXNE|8;
    unsigned n=m.reads;
    assert(cb_uart_read(&io,0,&b)==CB_UART_FAULT&&m.reads==n+2);
    m.reg[0]=CB_UART_TXE;
    assert(cb_uart_write(&io,0,42)&&m.reg[1]==42&&m.writes==1);
    cb_update(&io,8,0xff,0x123);
    assert(m.reg[2]==0x23);
    return 0;
}
