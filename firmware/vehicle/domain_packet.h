#ifndef CB_DOMAIN_PACKET_H
#define CB_DOMAIN_PACKET_H
#include "state.h"
#include "codec.h"
enum { CB_DOMAIN_PACKET_COUNT=4, CB_DOMAIN_PACKET_MAX=9 };
static inline void cb_domain_le16(uint8_t *p,uint16_t v) { p[0]=(uint8_t)v;p[1]=(uint8_t)(v>>8); }
static inline void cb_domain_packet(const cb_vehicle *v,unsigned i,cb_packet *p,uint8_t seq) {
 const uint8_t valid=v->domain_valid;
 p->seq=seq;
 switch(i) {
 case 0:
  p->type=0x17;p->len=6;p->payload[0]=0;
  if(valid&1) {
   p->payload[0]=(uint8_t)(4|(v->motion.rpm_valid?1:0)|(v->motion.speed_valid?2:0));
   cb_domain_le16(p->payload+1,v->motion.rpm_valid?v->motion.rpm:0);
   cb_domain_le16(p->payload+3,v->motion.speed_valid?v->motion.speed_centi:0);
   p->payload[5]=v->motion.pedal_half;
  } break;
 case 1:
  p->type=0x11;p->len=6;p->payload[0]=(uint8_t)(((valid>>1)&1)|((valid>>3)&2));
  if(valid&2) {
   p->payload[1]=v->body.doors;p->payload[2]=v->body.flags;
   cb_domain_le16(p->payload+3,(uint16_t)v->body.ambient);
  }
  if(valid&16) p->payload[5]=v->belts;
  break;
 case 2:
  p->type=0x12;p->len=6;
  if(valid&8) {
   p->payload[0]=(uint8_t)(1|(v->climate.setpoint_valid?2:0)|(v->climate.airflow_valid?4:0));
   p->payload[1]=v->climate.flags;p->payload[2]=v->climate.fan;
   p->payload[3]=v->climate.setpoint_valid?v->climate.setpoint_half:0;
   p->payload[4]=v->climate.airflow;p->payload[5]=v->climate.ambient_selected?1:0;
  } break;
 case 3:
  p->type=0x13;p->len=9;
  if(valid&4) {
   p->payload[0]=(uint8_t)(8|v->trip.valid);
   cb_domain_le16(p->payload+1,v->trip.instant);
   cb_domain_le16(p->payload+3,v->trip.average);
   cb_domain_le16(p->payload+5,v->trip.range);
   p->payload[7]=v->trip.average_speed;p->payload[8]=v->trip.units;
  } break;
 default:p->len=0;break;
 }
}
#endif
