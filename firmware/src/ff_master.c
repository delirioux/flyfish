/* SPDX-License-Identifier: GPL-3.0-only */
/* FLYFISH's mix bus (fx.c mix_block, FELUCCA_FLYFISH): the whole mix, dry and wet, once a block, before MASTER; the
 * limiter and the soft clip stay after it. No compressor: the piano's own dynamics are the performance.
 *   ROOM   the first reflections of a small room, stereo (six a side, 7 to 38 ms), from the dry mix over its bass,
 *          ahead of the reverb; its level follows MIX's REVERB (0: none)
 *   EQ     fixed and light: about 1 dB out round 300 Hz, about 1.4 dB more air on top
 * Integers only (the audio ISR) */
#define FFM_LEN 2048u
static int16_t ffm_line[FFM_LEN] __attribute__((section(".pool")));
static volatile uint8_t ffm_room;                       /* 0..100 (ff_fw.c) */
static struct {
    uint32_t w;
    int32_t hp, rl, rr, rg;                             /* the room: its low cut, its top's damping, its level now */
    int32_t a[2], b[2], t[2];                           /* the EQ's one-poles a side (Q4) */
} ffm;
static const uint16_t FFM_TL[6] = {331, 547, 811, 1063, 1381, 1663}, FFM_TR[6] = {397, 613, 743, 1151, 1297, 1613};
static const int16_t FFM_TG[6] = {13000, -11000, 9500, 8000, -6500, 5000};      /* Q15 */

/* l, r: the dry mix; wet: the buses, the same to both; the result in l and r, wet cleared */
static __attribute__((noinline)) void ffm_block(int32_t *l, int32_t *r, int32_t *wet_, uint32_t n)
{
    uint32_t i, k, room = ffm_room;
    int32_t rt = (int32_t)(room < 30u ? room * 394u : 11820u + (room - 30u) * 112u);   /* Q15 */
    ffm.rg += (rt - ffm.rg) / 16;
    if (rt - ffm.rg < 16 && ffm.rg - rt < 16)
        ffm.rg = rt;
    for (i = 0; i < n; i++) {
        int32_t x = (l[i] + r[i]) >> 1, y[2], el = 0, er = 0;
        ffm.hp += ((x << 4) - ffm.hp) >> 5;             /* (~220 Hz) */
        ffm_line[ffm.w & (FFM_LEN - 1u)] = (int16_t)clamp((x - (ffm.hp >> 4)) >> 1, -32767, 32767);
        for (k = 0; k < 6u; k++) {
            el += ffm_line[(ffm.w - FFM_TL[k]) & (FFM_LEN - 1u)] * FFM_TG[k] >> 14;
            er += ffm_line[(ffm.w - FFM_TR[k]) & (FFM_LEN - 1u)] * FFM_TG[k] >> 14;
        }
        ffm.w++;
        ffm.rl += ((el << 4) - ffm.rl) >> 1;            /* (~5 kHz: walls, not mirrors) */
        ffm.rr += ((er << 4) - ffm.rr) >> 1;
        y[0] = l[i] + wet_[i] + mulq16(ffm.rl >> 4, (uint32_t)ffm.rg << 1);
        y[1] = r[i] + wet_[i] + mulq16(ffm.rr >> 4, (uint32_t)ffm.rg << 1);
        for (k = 0; k < 2u; k++) {
            int32_t v = y[k] << 4;
            ffm.a[k] += mulq16(v - ffm.a[k], 5367u);    /* 600 Hz */
            ffm.b[k] += mulq16(v - ffm.b[k], 1385u);    /* 150 Hz: between them the low-mids */
            ffm.t[k] += mulq16(v - ffm.t[k], 41368u);   /* 7 kHz */
            v += mulq16(v - ffm.t[k], 14000u) - mulq16(ffm.a[k] - ffm.b[k], 11500u);
            y[k] = v >> 4;
        }
        l[i] = y[0];
        r[i] = y[1];
        wet_[i] = 0;
    }
}
