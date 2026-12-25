#include <assert.h>
#include "reverse.h"
int main(void){
 cb_reverse r={0};
 assert(!cb_reverse_step(&r,0,false,true));
 assert(!cb_reverse_step(&r,10,true,true));
 assert(!cb_reverse_step(&r,409,true,true));
 assert(cb_reverse_step(&r,410,true,true));
 assert(!cb_reverse_step(&r,411,true,false));
 assert(!cb_reverse_step(&r,420,true,true));
 assert(!cb_reverse_step(&r,500,false,true));
 assert(!cb_reverse_step(&r,501,true,true));
 assert(!cb_reverse_step(&r,900,true,true));
 assert(cb_reverse_step(&r,901,true,true));
 assert(!cb_reverse_configure(&r,2001));
 assert(!cb_reverse_configure(&r,11));
 assert(cb_reverse_configure(&r,2000));
 assert(cb_reverse_step(&r,902,true,true));
 assert(!cb_reverse_step(&r,903,false,true));
 assert(!cb_reverse_step(&r,UINT32_MAX-999,true,true));
 assert(!cb_reverse_step(&r,999,true,true));
 assert(cb_reverse_step(&r,1000,true,true));
 assert(!cb_reverse_step(&r,1001,true,false));
 assert(cb_reverse_configure(&r,0));
 assert(cb_reverse_step(&r,1002,true,true));
 assert(!cb_reverse_step(&r,1003,false,true));
 assert(cb_reverse_configure(&r,400));
 assert(!cb_reverse_step(&r,1100,true,true));
 assert(cb_reverse_configure(&r,100));
 assert(cb_reverse_step(&r,1200,true,true));
 return 0;
}
