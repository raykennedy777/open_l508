/* Geometry and shared types of the open L508 radar application. */
#ifndef RADAR_H
#define RADAR_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/* Stock 0.112 chirp geometry */
#define CHIRPS        128u
#define CHIRP_SAMPLES 164u              /* DAC and ADC transfers for one chirp */
#define CHIRP_SKIP    34u               /* flyback and settling samples */
#define FFT_N         128u              /* samples per chirp and chirps per frame */
#define RANGE_BINS    64u
#define RANGE_BIN_M   2.4f
#define VEL_BIN_MPS   0.49f
#define CHIRP_PERIOD_CYC 23902u         /* 99.59 us at 240 MHz (stock constant) */

#define MAX_DETS    32u
#define MAX_TRACKS  16u
#define MAX_REPORT  8u

#ifndef BUILD_TAG
#define BUILD_TAG "open001"             /* 7 characters. Stock has "ea64fb9" in this slot */
#endif
#define FW_MAJOR 0u                     /* version for Q 0x22 and Q 0x29: 0.112 */
#define FW_MINOR 0x70u

enum { CFAR_OS = 0, CFAR_CA = 1 };
#define CFG_FLAG_ADAPTIVE_IDLE 0x01u
#define CFG_FLAG_WARMUP_WFI    0x02u
#define CFG_FLAGS_ALL          0x03u

typedef struct {
    uint8_t sleep_ms;        /* frame period = 95 ms + sleep_ms, as in stock */
    uint8_t idle_sleep_ms;
    uint8_t hold_frames;     /* empty frames before the idle rate */
    uint8_t confirm_hits;
    uint8_t cfar_mode;
    uint8_t flags;
    float mag_offset_db;     /* moves the start magnitude table */
    float cfar_db;
    float ttc_range_m;
    float snr_db[3];         /* tiers for TTC < 6.5, 5.0, 4.0 s */
    float min_closing_mps;
    float far_snr_db;        /* necessary SNR beyond 110 m */
    float shadow_m;          /* merge distance at equal speed */
} radar_cfg_t;

typedef struct {
    float range_m;
    float closing_mps;       /* positive = target comes nearer */
    float snr_db;
    float mag_db;            /* 20 log10 |X| of the Hann range-Doppler cell */
    bool strong;             /* above the start magnitude table: can start a track */
} detection_t;

typedef struct {
    float range_m;
    float closing_mps;
} target_t;

typedef struct {
    uint16_t adc_min, adc_max, adc_clipped;
    float adc_mean;
    uint8_t noise_hdb[RANGE_BINS];   /* row noise, 0.5 dB steps */
    uint8_t peak_hdb[RANGE_BINS];    /* row peak, 0.5 dB steps */
    uint8_t peak_dopp[RANGE_BINS];   /* Doppler bin of the row peak */
} dsp_diag_t;

/* fastmath.c */
float fm_log2(float x);              /* x > 0 */
float fm_exp2(float x);
float fm_db_power(float p);          /* 10 log10 p */
float fm_from_db(float db);          /* 10^(db / 10) */
float fm_sin_2pi(float turns);       /* sin(2 pi turns) for 0 <= turns <= 1 */
static inline float fm_abs(float x) { return x < 0.0f ? -x : x; }

/* fft.c */
void fft_init(void);
void fft128(float *re_im);           /* in place, 128 complex values, interleaved */
const float *fft_hann(void);

/* radar_dsp.c */
void dsp_init(void);
uint16_t *dsp_chirp_slot(uint32_t chirp);   /* 128 raw ADC samples of one chirp */
uint32_t dsp_process(const radar_cfg_t *cfg, bool full_doppler, detection_t *out,
                     dsp_diag_t *diag);
float dsp_floor_db(float range_m);
float dsp_cell_power(uint32_t range_bin, uint32_t doppler_bin);

/* tracker.c */
typedef struct {
    uint8_t state;           /* 0 free, 1 tentative, 2 confirmed */
    uint8_t misses;
    bool reported;
    uint16_t hits;
    float range_m, closing_mps, snr_db;
} track_t;
typedef struct { track_t t[MAX_TRACKS]; } tracker_t;
void tracker_init(tracker_t *tr);
void tracker_update(tracker_t *tr, const radar_cfg_t *cfg, const detection_t *d, uint32_t n, float dt);
uint32_t tracker_report(tracker_t *tr, const radar_cfg_t *cfg, target_t out[MAX_REPORT]);
uint32_t tracker_live(const tracker_t *tr);

/* vco_comp.c: temperature compensation of the VCO bias (DAC2) */
typedef struct { uint16_t s[6]; uint8_t n; bool have_ref; float ref, offset_v; } vco_comp_t;
void vco_init(vco_comp_t *v);
void vco_sample(vco_comp_t *v, uint16_t adc);
uint16_t vco_dac(const vco_comp_t *v);
uint16_t volts_to_dac(float v);
void vco_ramp(uint16_t out[CHIRP_SAMPLES]);

/* config.c: TUN1 over W 0x23 / MG 0xAE, readback over W 0x21 / AT 0xAC */
void cfg_defaults(radar_cfg_t *c);
enum { TUN_NO_CHANGE = 0, TUN_SET = 1, TUN_RESET = 2, TUN_BAD_CRC = 0x81, TUN_BAD_VALUE = 0x82, TUN_BAD_OP = 0x83 };
enum { TUN_OP_READ = 0, TUN_OP_SET = 1, TUN_OP_RESET = 2, TUN_OP_PAGE = 3 };
enum { PAGE_CONFIG = 0, PAGE_SPECTRUM = 1, PAGE_TRACKS = 2, PAGE_COUNT = 3 };
typedef struct { radar_cfg_t cfg; uint8_t page, status, accepted, rejected; } tune_t;
void tune_init(tune_t *t);
void tune_request(tune_t *t, const uint8_t p[240]);
void tune_pack(const tune_t *t, uint8_t p[96]);
uint16_t crc16_ibm(const uint8_t *p, size_t n);

/* selftest.c: stock Mode 1 (MG 0xAB / 0xAC / 0xAD) */
void selftest_begin(const uint8_t req[240]);
void selftest_frame(const detection_t *d, uint32_t n, float dt_ms);
void selftest_result(uint8_t out[240]);
bool selftest_running(void);

/* Little-endian helpers */
static inline void put_u16(uint8_t *p, uint32_t v) { p[0] = (uint8_t)v; p[1] = (uint8_t)(v >> 8); }
static inline void put_u32(uint8_t *p, uint32_t v) { put_u16(p, v); put_u16(p + 2, v >> 16); }
static inline uint32_t get_u32(const uint8_t *p)
{
    return (uint32_t)p[0] | (uint32_t)p[1] << 8 | (uint32_t)p[2] << 16 | (uint32_t)p[3] << 24;
}
typedef union { float f; uint32_t u; int32_t i; } fbits_t;
static inline void put_f32(uint8_t *p, float v) { fbits_t b; b.f = v; put_u32(p, b.u); }
static inline float get_f32(const uint8_t *p) { fbits_t b; b.u = get_u32(p); return b.f; }

#endif
