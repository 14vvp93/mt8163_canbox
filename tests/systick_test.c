#include "systick.h"
#include <assert.h>
int main(void) {
    uint32_t v=0;
    assert(cb_systick_reload(36000000,&v)&&v==35999);
    assert(cb_systick_reload(4000000,&v)&&v==3999);
    assert(!cb_systick_reload(999,&v));
    assert(!cb_systick_reload(1001,&v));
    return 0;
}
