#ifndef L508_RADAR_PROTOCOL_H
#define L508_RADAR_PROTOCOL_H

#include <stdint.h>

#define L508_MAX_TARGETS 8
#define L508_AT_MAX_FRAME 260
#define L508_AT_MAX_PAYLOAD 252

/* One target from a 0xAA report. Units are the upstream radar module's
 * floats (verified in emulation as metres / metres-per-second). */
typedef struct {
    float range_m;
    float closing_mps;
} l508_target_t;

typedef struct {
    uint8_t count;
    l508_target_t targets[L508_MAX_TARGETS];
} l508_target_report_t;

/* Parsed AT frame. `payload` points into the parser's buffer and is valid
 * until the next feed call. */
typedef struct {
    uint8_t type;
    uint8_t seq;
    const uint8_t *payload;
    uint16_t payload_len;
} l508_at_frame_t;

typedef struct {
    uint8_t buf[L508_AT_MAX_FRAME];
    uint16_t len;
} l508_at_parser_t;

void l508_at_parser_init(l508_at_parser_t *p);

/* Feed one byte. Returns 1 when a complete, checksum-valid frame was found
 * (written to *out); 0 otherwise. Bad frames are dropped and the parser
 * re-synchronises on the next "AT". */
int l508_at_parser_feed(l508_at_parser_t *p, uint8_t byte,
                        l508_at_frame_t *out);

/* Parse an 0xAA payload (80 bytes starting at frame offset 5). Returns 0 on
 * success, -1 if the payload is too short/malformed. */
int l508_parse_target_report(const uint8_t *payload, uint16_t len,
                             l508_target_report_t *out);

/* Build an nRF -> radar "MG" frame.
 * Format: 'M' 'G' cmd len payload[len-5] checksum '\r' '\n'
 * len is the total frame length (payload_len + 7). checksum is the 8-bit sum
 * of bytes [0 .. len-3]. Returns total length, or 0 if cap is too small. */
uint16_t l508_build_mg_frame(uint8_t cmd, const uint8_t *payload,
                             uint16_t payload_len, uint8_t *out,
                             uint16_t cap);

/* Build the 7-byte payload-less MG frame (e.g. cmd 0x00 -> 4d 47 00 07 9b 0d 0a). */
uint16_t l508_build_mg_simple(uint8_t cmd, uint8_t *out, uint16_t cap);

#endif /* L508_RADAR_PROTOCOL_H */
