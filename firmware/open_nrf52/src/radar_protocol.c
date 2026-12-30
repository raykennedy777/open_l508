#include "l508/radar_protocol.h"

#include "l508/string_compat.h"

static uint8_t checksum8(const uint8_t *data, uint16_t n)
{
    uint8_t sum = 0;
    for (uint16_t i = 0; i < n; i++) {
        sum = (uint8_t)(sum + data[i]);
    }
    return sum;
}

void l508_at_parser_init(l508_at_parser_t *p)
{
    p->len = 0;
}

static void parser_drop(l508_at_parser_t *p, uint16_t n)
{
    if (n >= p->len) {
        p->len = 0;
        return;
    }
    memmove(p->buf, p->buf + n, (size_t)(p->len - n));
    p->len = (uint16_t)(p->len - n);
}

int l508_at_parser_feed(l508_at_parser_t *p, uint8_t byte,
                        l508_at_frame_t *out)
{
    if (p->len >= L508_AT_MAX_FRAME) {
        /* Overflow: drop oldest byte and try to resync. */
        parser_drop(p, 1);
    }
    p->buf[p->len++] = byte;

    for (;;) {
        /* Scan for the "AT" prefix (same idea as stock parser 0x2ED18). */
        uint16_t start = 0;
        while (start + 1 < p->len &&
               !(p->buf[start] == 'A' && p->buf[start + 1] == 'T')) {
            start++;
        }
        if (start > 0) {
            if (start + 1 >= p->len) {
                /* Keep a possible trailing 'A'. */
                if (p->buf[p->len - 1] == 'A') {
                    parser_drop(p, (uint16_t)(p->len - 1));
                } else {
                    p->len = 0;
                }
                return 0;
            }
            parser_drop(p, start);
        }
        if (p->len < 4) {
            return 0;
        }
        if (p->buf[0] != 'A' || p->buf[1] != 'T') {
            parser_drop(p, 1);
            continue;
        }
        uint8_t flen = p->buf[3];
        if (flen < 8) {
            parser_drop(p, 1);
            continue;
        }
        if (p->len < flen) {
            return 0;
        }
        if (p->buf[flen - 2] != '\r' || p->buf[flen - 1] != '\n') {
            parser_drop(p, 1);
            continue;
        }
        uint8_t want = checksum8(p->buf, (uint16_t)(flen - 3));
        if (p->buf[flen - 3] != want) {
            parser_drop(p, 1);
            continue;
        }
        out->type = p->buf[2];
        out->seq = p->buf[4];
        out->payload = &p->buf[5];
        out->payload_len = (uint16_t)(flen - 8);
        parser_drop(p, flen);
        return 1;
    }
}

static uint32_t rd_u32le(const uint8_t *p)
{
    return (uint32_t)p[0] | ((uint32_t)p[1] << 8) |
           ((uint32_t)p[2] << 16) | ((uint32_t)p[3] << 24);
}

static float rd_f32le(const uint8_t *p)
{
    uint32_t bits = rd_u32le(p);
    float f;
    memcpy(&f, &bits, sizeof(f));
    return f;
}

int l508_parse_target_report(const uint8_t *payload, uint16_t len,
                             l508_target_report_t *out)
{
    if (payload == 0 || out == 0 || len < 80) {
        return -1;
    }
    uint8_t count = payload[4];
    if (count > L508_MAX_TARGETS) {
        count = L508_MAX_TARGETS;
    }
    out->count = count;
    for (uint8_t i = 0; i < L508_MAX_TARGETS; i++) {
        if (i < count) {
            uint16_t off = (uint16_t)(8 + 8 * i);
            out->targets[i].range_m = rd_f32le(payload + off);
            out->targets[i].closing_mps = rd_f32le(payload + off + 4);
        } else {
            out->targets[i].range_m = 0.0f;
            out->targets[i].closing_mps = 0.0f;
        }
    }
    return 0;
}

uint16_t l508_build_mg_frame(uint8_t cmd, const uint8_t *payload,
                             uint16_t payload_len, uint8_t *out,
                             uint16_t cap)
{
    uint16_t total = (uint16_t)(payload_len + 7);
    if (out == 0 || total > 255 || total > cap) {
        return 0;
    }
    out[0] = 'M';
    out[1] = 'G';
    out[2] = cmd;
    out[3] = (uint8_t)total;
    if (payload_len > 0) {
        if (payload == 0) {
            return 0;
        }
        memcpy(&out[4], payload, payload_len);
    }
    /* Checksum covers M G cmd len payload = total - 3 bytes. */
    out[total - 3] = checksum8(out, (uint16_t)(total - 3));
    out[total - 2] = '\r';
    out[total - 1] = '\n';
    return total;
}

uint16_t l508_build_mg_simple(uint8_t cmd, uint8_t *out, uint16_t cap)
{
    return l508_build_mg_frame(cmd, 0, 0, out, cap);
}
