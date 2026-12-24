#include "engine.h"
#include "body.h"
#include <assert.h>
int main(void) {
 cb_can_frame f={.id=0x201,.len=8,.data={0x0b,0xb8,0,0,0x27,0x10,100,0}};
 cb_motion_candidate m;cb_body_candidate b;
 assert(cb_motion_decode(&f,&m)&&m.rpm==3000&&m.speed_centi==10000&&m.pedal_half==100);
 f.data[0]=0x80;f.data[1]=0;assert(cb_motion_decode(&f,&m)&&!m.rpm_valid);
 f.len=7;assert(!cb_motion_decode(&f,&m));
 f=(cb_can_frame){.id=0x433,.len=8,.data={0x88,0,0,0x43,0,1,64,0}};
 assert(cb_body_decode(&f,&b)&&b.doors==0x88&&b.flags==0x43&&b.ambient==20);
 f.remote=true;assert(!cb_body_decode(&f,&b));
 return 0;
}
