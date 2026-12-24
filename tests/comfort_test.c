#include "trip.h"
#include "climate.h"
#include "body.h"
#include <assert.h>
int main(void) {
 cb_trip_candidate t;cb_climate_candidate c;uint8_t bits;
 cb_can_frame f={.id=0x400,.len=8,.data={0,42,0,65,255,254,1,44}};
 assert(cb_trip_decode(&f,&t)&&t.instant==65&&t.average==0&&t.range==300&&t.valid==5);
 f.data[2]=255;f.data[3]=255;assert(cb_trip_decode(&f,&t)&&t.valid==4);
 f=(cb_can_frame){.id=0x2a0,.len=4,.data={2,0x22,8,32}};
 assert(cb_climate_decode(&f,&c)&&c.on&&c.fan==3&&c.setpoint_half==45&&c.setpoint_valid&&c.ambient_selected);
 f.data[1]=0xfa;assert(cb_climate_decode(&f,&c)&&!c.setpoint_valid);
 f.data[3]=0;assert(cb_climate_decode(&f,&c)&&!c.on&&!c.setpoint_valid);
 f=(cb_can_frame){.id=0x460,.len=8,.data={0,0x60}};
 assert(cb_belt_decode(&f,&bits)&&bits==3);
 f.extended=true;assert(!cb_belt_decode(&f,&bits));
 return 0;
}
