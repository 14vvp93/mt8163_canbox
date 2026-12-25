#include "state.h"
#include "fuel_packet.h"
#include "domain_packet.h"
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
 cb_vehicle v={0};
 f=(cb_can_frame){.id=0x201,.len=8,.data={0x03,0xe8,0,0,0x01,0x2c,20}};
 assert(cb_vehicle_decode(&v,&f,100)&&v.motion.rpm==1000&&v.motion.speed_centi==300);
 assert(v.domain_valid==1);
 f.len=7;assert(!cb_vehicle_decode(&v,&f,200)&&v.domain_tick[0]==100);
 f=(cb_can_frame){.id=0x433,.len=8,.data={0x88}};
 assert(cb_vehicle_decode(&v,&f,150)&&v.body.doors==0x88);
 cb_domains_expire(&v,200,100);assert(v.domain_valid==2);
 cb_domains_expire(&v,250,100);assert(v.domain_valid==0);
 cb_fuel_counter fuel={0};
 f=(cb_can_frame){.id=0x420,.len=8,.data={80,0,255}};
 assert(cb_fuel_observe(&fuel,&f,0,250,32));
 f.data[2]=1;assert(cb_fuel_observe(&fuel,&f,100,250,32)&&fuel.steps==2);
 f.data[2]=223;assert(cb_fuel_observe(&fuel,&f,200,250,32)&&fuel.steps==2&&fuel.gaps==1);
 cb_fuel_break(&fuel);assert(!fuel.seen&&fuel.gaps==2);
 f.data[2]=5;assert(cb_fuel_observe(&fuel,&f,300,250,32)&&fuel.steps==2);
 f.data[2]=6;assert(cb_fuel_observe(&fuel,&f,600,250,32)&&fuel.steps==2&&fuel.gaps==3);
 cb_packet packet={0};
 fuel.steps=0x12345678;fuel.gaps=3;fuel.tick=600;
 cb_fuel_packet(&fuel,&packet,7);
 assert(packet.type==0x16&&packet.len==13&&packet.seq==7);
 assert(packet.payload[0]==1&&packet.payload[1]==0x78&&packet.payload[4]==0x12);
 assert(packet.payload[5]==3&&packet.payload[9]==0x58&&packet.payload[10]==2);
 cb_fuel_break(&fuel);cb_fuel_packet(&fuel,&packet,8);
 assert(packet.payload[0]==0&&packet.payload[1]==0x78&&packet.payload[5]==4);
 v=(cb_vehicle){0};v.domain_valid=1;v.motion.rpm=1000;v.motion.rpm_valid=true;
 packet=(cb_packet){0};cb_domain_packet(&v,0,&packet,1);
 assert(packet.type==0x17&&packet.len==6&&packet.payload[0]==5&&packet.payload[1]==0xe8&&packet.payload[2]==3);
 v.domain_valid=16;v.belts=3;packet=(cb_packet){0};cb_domain_packet(&v,1,&packet,2);
 assert(packet.type==0x11&&packet.payload[0]==2&&packet.payload[5]==3&&packet.payload[1]==0);
 v.domain_valid=0;packet=(cb_packet){0};cb_domain_packet(&v,2,&packet,3);
 assert(packet.type==0x12&&packet.payload[0]==0);
 /* Exercise every airflow selector and the invalid selector. */
 const uint8_t a[]={1,1,0,4,4,5}, b[]={0,128,128,128,0,0};
 for(unsigned i=0;i<6;++i){
  f=(cb_can_frame){.id=0x2a0,.len=4,.data={2,0x22,a[i],(uint8_t)(b[i]|8)}};
  assert(cb_vehicle_decode(&v,&f,300));
  assert(v.climate.airflow==(i<5?i+1:0));
  assert(v.climate.airflow_valid==(i<5));
 }
 packet=(cb_packet){0};cb_domain_packet(&v,2,&packet,4);
 assert(packet.type==0x12&&packet.payload[0]==3&&packet.payload[3]==44&&packet.payload[5]==1);
 f=(cb_can_frame){.id=0x400,.len=8,.data={0,42,0,65,255,254,1,44}};
 assert(cb_vehicle_decode(&v,&f,301));
 packet=(cb_packet){0};cb_domain_packet(&v,3,&packet,5);
 assert(packet.type==0x13&&packet.len==9&&packet.payload[0]==13&&packet.payload[1]==65&&packet.payload[5]==44&&packet.payload[6]==1);
 f=(cb_can_frame){.id=0x460,.len=8,.data={0,0x60}};
 assert(cb_vehicle_decode(&v,&f,302)&&v.belts==3);
 f=(cb_can_frame){.id=0x433,.len=8,.data={0x88}};
 assert(cb_vehicle_decode(&v,&f,303));
 packet=(cb_packet){0};cb_domain_packet(&v,1,&packet,6);
 assert(packet.payload[0]==3&&packet.payload[1]==0x88&&packet.payload[5]==3);
 cb_domain_packet(&v,4,&packet,7);assert(packet.len==0);
 const uint16_t ids[]={0x433,0x400,0x2a0,0x460,0x777};
 for(unsigned i=0;i<5;++i){
  f=(cb_can_frame){.id=ids[i],.len=1};
  assert(!cb_vehicle_decode(&v,&f,400));
 }
 return 0;
}
