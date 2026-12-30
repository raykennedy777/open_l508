/* MG / AT framing: 'M' 'G' cmd len payload sum CR LF. sum = 8-bit sum of all bytes before it. */
#include "mg_proto.h"

#define MG_MIN 7u
#define MG_MAX 247u
#define STALL_MS 50u                    /* the longest frame needs 21.4 ms on the wire */

static uint8_t s_buf[MG_MAX];
static uint32_t s_len, s_last_ms;

bool mg01_match(uint8_t *state, uint8_t byte)
{
    static const uint8_t pat[7] = { 'M', 'G', 0x01, 0x07, 0x9C, '\r', '\n' };
    if (byte == pat[*state]) {
        if (++*state == sizeof pat) {
            *state = 0;
            return true;
        }
    } else {
        *state = byte == 'M' ? 1u : 0u;
    }
    return false;
}

static uint8_t sum8(const uint8_t *p, uint32_t n)
{
    uint32_t s = 0;
    while (n--) {
        s += *p++;
    }
    return (uint8_t)s;
}

/* Fill in header, length and trailer. The payload is already at f + 4. */
static void at_finish(uint8_t *f, uint8_t type, uint32_t len)
{
    f[0] = 'A';
    f[1] = 'T';
    f[2] = type;
    f[3] = (uint8_t)len;
    f[len - 3u] = sum8(f, len - 3u);
    f[len - 2u] = '\r';
    f[len - 1u] = '\n';
    plat_uart_write(f, len);
}

static void at_status(uint8_t type, uint8_t status)
{
    uint8_t f[8];
    f[4] = status;
    at_finish(f, type, sizeof f);
}

static void at_identity(void)
{
    static const uint8_t node[10] = { 1, 0, 0x40, 1, 7, 1, 1, FW_MAJOR, FW_MINOR, 0 };
    uint8_t f[18];
    f[4] = 0;
    for (uint32_t i = 0; i < sizeof node; i++) {
        f[5u + i] = node[i];
    }
    at_finish(f, 0x00, sizeof f);
}

/* 88 bytes: u8 seq = 0, u32 status = 0, u32 count, 8 x (f32 range, f32 closing), char tag[8] */
void at_send_targets(const target_t *t, uint32_t n)
{
    static const char tag[8] = BUILD_TAG;
    uint8_t f[88] = { 0 };
    n = n > MAX_REPORT ? MAX_REPORT : n;
    put_u32(f + 9, n);
    for (uint32_t i = 0; i < n; i++) {
        put_f32(f + 13 + 8u * i, t[i].range_m);
        put_f32(f + 17 + 8u * i, t[i].closing_mps);
    }
    for (uint32_t i = 0; i < sizeof tag; i++) {
        f[77u + i] = (uint8_t)tag[i];
    }
    at_finish(f, 0xAA, sizeof f);
}

static void dispatch(const uint8_t *f, uint32_t len)
{
    const uint8_t *payload = f + 4;
    switch (f[2]) {
    case 0x00:
        at_identity();
        break;
    case 0x01:                          /* the UART interrupt normally gets here first */
        if (!plat_enter_bootloader()) {
            at_status(0x01, 1);
        }
        break;
    case 0x02:
    case 0x06:
        at_status(f[2], 0);
        break;
    case 0x07:                          /* confirm the update: clear TAGM, compare the version */
        plat_clear_tagm();
        at_status(0x07, (len == 9u && payload[0] == FW_MAJOR && payload[1] == FW_MINOR) ? 0u : 1u);
        break;
    case 0xAB:
        if (len == MG_MAX) {
            plat_selftest_enter(payload);
            at_status(0xAB, 0);
        }
        break;
    case 0xAC: {
        uint8_t r[MG_MAX];
        plat_readback(r + 4);
        at_finish(r, 0xAC, sizeof r);
        break;
    }
    case 0xAD:
        plat_selftest_exit();
        at_status(0xAD, 0);
        break;
    case 0xAE:
        if (len == MG_MAX) {
            plat_tune(payload);
        }
        at_status(0xAE, 0);             /* always 0, as in stock. MG 0xAC shows the result */
        break;
    default:                            /* MG 03, 04, 05 are for the bootloader */
        break;
    }
}

static void drop(uint32_t n)
{
    s_len -= n;
    for (uint32_t i = 0; i < s_len; i++) {
        s_buf[i] = s_buf[i + n];
    }
}

/* A bad frame loses only its first byte. So a good frame after line noise is always found. */
static void scan(void)
{
    while (s_len > 0u) {
        if (s_buf[0] != 'M' || (s_len > 1u && s_buf[1] != 'G')) {
            drop(1);
            continue;
        }
        if (s_len < 4u) {
            return;
        }
        uint32_t len = s_buf[3];
        if (len < MG_MIN || len > MG_MAX) {
            drop(1);
            continue;
        }
        if (s_len < len) {
            return;
        }
        if (s_buf[len - 2u] != '\r' || s_buf[len - 1u] != '\n' || s_buf[len - 3u] != sum8(s_buf, len - 3u)) {
            drop(1);
            continue;
        }
        dispatch(s_buf, len);
        drop(len);
    }
}

void mg_init(void) { s_len = 0; }

void mg_rx(uint8_t byte, uint32_t now_ms)
{
    s_last_ms = now_ms;
    s_buf[s_len++] = byte;              /* scan() always leaves less than MG_MAX bytes */
    scan();
}

void mg_idle(uint32_t now_ms)
{
    if (s_len > 0u && now_ms - s_last_ms > STALL_MS) {  /* a cut frame must not block the next one */
        drop(1);
        scan();
    }
}
