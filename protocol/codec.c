#include "codec.h"
#include <string.h>
uint16_t cb_crc(const uint8_t *data, size_t n) {
    uint16_t crc = 0xffff;
    while (n--) {
        crc ^= (uint16_t)*data++ << 8;
        for (unsigned i = 0; i < 8; ++i)
            crc = (uint16_t)((crc << 1) ^ ((crc & 0x8000) ? 0x1021 : 0));
    }
    return crc;
}
size_t cb_encode(const cb_packet *p, uint8_t *out, size_t cap) {
    uint8_t raw[CB_RAW_MAX];
    size_t n = (size_t)p->len + 4;
    raw[0] = CB_VERSION; raw[1] = p->type; raw[2] = p->seq; raw[3] = p->len;
    memcpy(raw + 4, p->payload, p->len);
    uint16_t crc = cb_crc(raw, n);
    raw[n++] = (uint8_t)crc; raw[n++] = (uint8_t)(crc >> 8);
    if (cap < n + n / 254 + 2) return 0;
    size_t pos = 1, code_pos = 0;
    uint8_t code = 1;
    for (size_t i = 0; i < n; ++i) {
        if (raw[i] == 0) {
            out[code_pos] = code; code_pos = pos++; code = 1;
        } else {
            out[pos++] = raw[i];
            if (++code == 255) {
                out[code_pos] = code; code_pos = pos++; code = 1;
            }
        }
    }
    out[code_pos] = code; out[pos++] = 0;
    return pos;
}
int cb_decode(const uint8_t *wire, size_t n, cb_packet *p) {
    uint8_t raw[CB_RAW_MAX];
    size_t i = 0, pos = 0;
    if (n < 2 || n > CB_WIRE_MAX || wire[n-1] != 0) return 0;
    --n;
    while (i < n) {
        uint8_t code = wire[i++];
        if (!code || (size_t)(code-1) > n-i) return 0;
        for (unsigned j = 1; j < code; ++j) {
            if (pos == sizeof raw || !wire[i]) return 0;
            raw[pos++] = wire[i++];
        }
        if (code != 255 && i < n) {
            if (pos == sizeof raw) return 0;
            raw[pos++] = 0;
        }
    }
    if (pos < 6 || raw[0] != CB_VERSION || pos != (size_t)raw[3]+6) return 0;
    uint16_t crc = (uint16_t)(raw[pos-2] | ((uint16_t)raw[pos-1]<<8));
    if (cb_crc(raw, pos-2) != crc) return 0;
    p->type = raw[1]; p->seq = raw[2]; p->len = raw[3];
    memcpy(p->payload, raw+4, p->len);
    return 1;
}
int cb_rx_byte(cb_rx *rx, uint8_t byte, cb_packet *p) {
    if (!byte) {
        int ok = 0;
        if (!rx->discard && rx->len) {
            rx->data[rx->len++] = 0;
            ok = cb_decode(rx->data, rx->len, p);
        }
        rx->len = 0; rx->discard = 0;
        return ok;
    }
    if (!rx->discard) {
        if (rx->len == sizeof rx->data - 1) rx->discard = 1;
        else rx->data[rx->len++] = byte;
    }
    return 0;
}
