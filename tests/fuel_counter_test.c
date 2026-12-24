#include "fuel_counter.h"
#include <assert.h>
int main(void) {
 cb_fuel_counter s={0};cb_can_frame f={.id=0x420,.len=8};
 f.data[2]=254;assert(cb_fuel_observe(&s,&f,0,100,4));
 f.data[2]=1;assert(cb_fuel_observe(&s,&f,50,100,4)&&s.steps==3);
 assert(cb_fuel_observe(&s,&f,60,100,4)&&s.steps==3);
 f.data[2]=20;assert(cb_fuel_observe(&s,&f,70,100,4)&&s.steps==3&&s.gaps==1);
 f.data[2]=21;assert(cb_fuel_observe(&s,&f,200,100,4)&&s.gaps==2);
 cb_fuel_break(&s);assert(!s.seen&&s.gaps==3);
 f.data[2]=99;assert(cb_fuel_observe(&s,&f,210,100,4)&&s.steps==3);
 f.data[2]=100;assert(cb_fuel_observe(&s,&f,220,0,0)&&s.steps==3&&s.gaps==4);
 f.remote=true;assert(!cb_fuel_observe(&s,&f,230,100,4));
 return 0;
}
