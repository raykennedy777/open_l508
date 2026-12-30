/* Run-time configuration. RAM only: a reset restores the defaults.
 *
 * Request (W 0x23, MG 0xAE) and reply page 0 (W 0x21, AT 0xAC) have the same base block. It is the
 * block of tools/l508_ctl.py tune-live and of the patched stock image:
 *   0  "TUN1"
 *   4  u8 operation: 0 read, 1 set, 2 reset, 3 page. In the reply: status
 *   5  u8 sleep_ms (operation 3: page), u8 idle_sleep_ms, u8 hold_frames
 *   8  f32 mag_offset_db, cfar_db, ttc_range_m, snr1, snr2, snr3
 *  32  u16 CRC-16/IBM of bytes 0..31
 * Reply only: 34 u8 version, 35 u8 flags, 36 u8 accepted, 37 u8 rejected, 40 defaults (32 bytes)
 * Optional block of this firmware, at 72 in both directions:
 *  72  "EXT1", u8 confirm_hits, u8 cfar_mode, u8 flags, u8 0
 *  80  f32 min_closing_mps, far_snr_db, shadow_m
 *  92  u16 CRC of bytes 72..91
 *
 * The nRF puts the two bytes 57 23 before the W 0x23 payload (nRF 0.116, 0x0002e522). So the
 * request starts at offset 2 on the device, and at offset 0 in a direct MG 0xAE frame.
 */
#include "radar.h"

void cfg_defaults(radar_cfg_t *c)
{
    *c = (radar_cfg_t){
        .sleep_ms = 30, .idle_sleep_ms = 150, .hold_frames = 40, .confirm_hits = 4,
        .cfar_mode = CFAR_OS, .flags = CFG_FLAGS_ALL,
        .mag_offset_db = -1.5f, .cfar_db = 16.0f, .ttc_range_m = 52.0f,
        .snr_db = { 20.0f, 22.0f, 24.0f },
        .min_closing_mps = 1.0f, .far_snr_db = 20.0f, .shadow_m = 5.0f,
    };
}

uint16_t crc16_ibm(const uint8_t *p, size_t n)
{
    uint32_t crc = 0;
    while (n--) {
        crc ^= *p++;
        for (int i = 0; i < 8; i++) {
            crc = (crc & 1u) ? (crc >> 1) ^ 0xA001u : crc >> 1;
        }
    }
    return (uint16_t)crc;
}

static bool is_magic(const uint8_t *p, char a, char b, char c)
{
    return p[0] == (uint8_t)a && p[1] == (uint8_t)b && p[2] == (uint8_t)c && p[3] == '1';
}
static bool crc_ok(const uint8_t *p, size_t n)
{
    return crc16_ibm(p, n) == (uint16_t)(p[n] | p[n + 1u] << 8);
}
static bool in(float x, float lo, float hi) { return x >= lo && x <= hi; }     /* false for NaN */

/* The ranges of the base block are those of tools/tune_at32.py. */
static bool cfg_valid(const radar_cfg_t *c)
{
    return c->sleep_ms >= 1u && c->idle_sleep_ms >= c->sleep_ms && c->idle_sleep_ms <= 250u
        && c->hold_frames >= 25u        /* the nRF needs 22 empty reports to clear a target */
        && c->confirm_hits >= 2u && c->confirm_hits <= 12u && c->cfar_mode <= CFAR_CA
        && (c->flags & ~CFG_FLAGS_ALL) == 0u
        && in(c->mag_offset_db, -10.0f, 6.0f) && in(c->cfar_db, 12.0f, 20.0f)
        && in(c->ttc_range_m, 0.0f, 200.0f) && in(c->snr_db[0], 0.0f, 60.0f)
        && in(c->snr_db[1], 0.0f, 60.0f) && in(c->snr_db[2], 0.0f, 60.0f)
        && in(c->min_closing_mps, 0.5f, 10.0f) && in(c->far_snr_db, 0.0f, 60.0f)
        && in(c->shadow_m, 0.0f, 20.0f);
}

/* All or nothing: a bad value leaves the active configuration as it was. */
static uint8_t apply(tune_t *t, const uint8_t *p)
{
    radar_cfg_t n = t->cfg;
    if (!crc_ok(p, 32)) {
        return TUN_BAD_CRC;
    }
    switch (p[4]) {
    case TUN_OP_READ:
        t->page = PAGE_CONFIG;
        return TUN_NO_CHANGE;
    case TUN_OP_PAGE:
        if (p[5] >= PAGE_COUNT) {
            return TUN_BAD_VALUE;
        }
        t->page = p[5];
        return TUN_NO_CHANGE;
    case TUN_OP_RESET:
        cfg_defaults(&n);
        break;
    case TUN_OP_SET:
        n.sleep_ms = p[5];
        n.idle_sleep_ms = p[6];
        n.hold_frames = p[7];
        n.mag_offset_db = get_f32(p + 8);
        n.cfar_db = get_f32(p + 12);
        n.ttc_range_m = get_f32(p + 16);
        for (uint32_t i = 0; i < 3u; i++) {
            n.snr_db[i] = get_f32(p + 20 + 4u * i);
        }
        if (is_magic(p + 72, 'E', 'X', 'T')) {
            if (!crc_ok(p + 72, 20)) {
                return TUN_BAD_CRC;
            }
            n.confirm_hits = p[76];
            n.cfar_mode = p[77];
            n.flags = p[78];
            n.min_closing_mps = get_f32(p + 80);
            n.far_snr_db = get_f32(p + 84);
            n.shadow_m = get_f32(p + 88);
        }
        break;
    default:
        return TUN_BAD_OP;
    }
    if (!cfg_valid(&n)) {
        return TUN_BAD_VALUE;
    }
    t->cfg = n;
    return p[4] == TUN_OP_SET ? TUN_SET : TUN_RESET;
}

void tune_init(tune_t *t)
{
    *t = (tune_t){ 0 };
    cfg_defaults(&t->cfg);
}

/* Data without the TUN1 mark has no effect, as in stock. */
void tune_request(tune_t *t, const uint8_t p[240])
{
    uint32_t o = is_magic(p, 'T', 'U', 'N') ? 0u : 2u;
    if (!is_magic(p + o, 'T', 'U', 'N')) {
        return;
    }
    uint8_t r = apply(t, p + o);
    if (r == TUN_NO_CHANGE) {           /* read or page: keep the status of the last change */
        return;
    }
    t->status = r;
    t->page = PAGE_CONFIG;              /* the next reply must show the status */
    if (r >= TUN_BAD_CRC) {
        t->rejected++;
    } else {
        t->accepted++;
    }
}

static void pack_base(const radar_cfg_t *c, uint8_t op, uint8_t p[32])
{
    p[0] = 'T'; p[1] = 'U'; p[2] = 'N'; p[3] = '1';
    p[4] = op;
    p[5] = c->sleep_ms;
    p[6] = c->idle_sleep_ms;
    p[7] = c->hold_frames;
    put_f32(p + 8, c->mag_offset_db);
    put_f32(p + 12, c->cfar_db);
    put_f32(p + 16, c->ttc_range_m);
    for (uint32_t i = 0; i < 3u; i++) {
        put_f32(p + 20 + 4u * i, c->snr_db[i]);
    }
}

void tune_pack(const tune_t *t, uint8_t p[96])
{
    radar_cfg_t d;
    const radar_cfg_t *c = &t->cfg;
    cfg_defaults(&d);
    pack_base(c, t->status, p);
    put_u16(p + 32, crc16_ibm(p, 32));
    p[34] = 1;                          /* version */
    p[35] = 3;                          /* adaptive idle and no sticky TTC filter are in the image */
    p[36] = t->accepted;
    p[37] = t->rejected;
    p[38] = p[39] = 0;
    pack_base(&d, 0, p + 40);
    p[72] = 'E'; p[73] = 'X'; p[74] = 'T'; p[75] = '1';
    p[76] = c->confirm_hits;
    p[77] = c->cfar_mode;
    p[78] = c->flags;
    p[79] = 0;
    put_f32(p + 80, c->min_closing_mps);
    put_f32(p + 84, c->far_snr_db);
    put_f32(p + 88, c->shadow_m);
    put_u16(p + 92, crc16_ibm(p + 72, 20));
    p[94] = p[95] = 0;
}
