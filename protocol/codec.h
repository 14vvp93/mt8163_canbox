#ifndef CANBOX_CODEC_H
#define CANBOX_CODEC_H
#include <stddef.h>
#include <stdint.h>
enum { CB_VERSION = 1, CB_PAYLOAD_MAX = 255, CB_RAW_MAX = 261, CB_WIRE_MAX = 264 };
typedef struct { uint8_t type, seq, len, payload[CB_PAYLOAD_MAX]; } cb_packet;
uint16_t cb_crc(const uint8_t *data, size_t n);
size_t cb_encode(const cb_packet *p, uint8_t *out, size_t cap);
int cb_decode(const uint8_t *wire, size_t n, cb_packet *p);
typedef struct { uint8_t data[CB_WIRE_MAX]; size_t len; uint8_t discard; } cb_rx;
int cb_rx_byte(cb_rx *rx, uint8_t byte, cb_packet *p);
#endif
