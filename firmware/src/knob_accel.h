/* SPDX-License-Identifier: GPL-3.0-only */
/* Faster knobs: a quick turn of a wide value goes up to eight times as far, a slow one stays a step a detent. The
 * method is Felucca's (ui_input.c, KNOB ACCEL): the speed is the time per detent, KA_RATE / ms: 25 ms x2, 16 ms x3,
 * 12 ms x4, 6 ms or less x8. The longer of the last two detents' times counts, and only while the turn goes on one
 * way: the first two detents, a single quick one (a bounce) and a reversal are one step each. */
#ifndef KNOB_ACCEL_H
#define KNOB_ACCEL_H
#include <stdbool.h>
#include <stdint.h>
#define KA_GAP 40u                                 /* ms per detent from which a turn is slow */
#define KA_RATE 50u
typedef struct {
    uint32_t ms;                                   /* when it last moved (wraps: only differences count) */
    uint32_t per;                                  /* its ms per detent then (KA_GAP and more: slow) */
    bool on, up;
} knob_accel_t;

/* s detents at now; steps: how many the value has from end to end (32 or fewer, or 0 for a list: never faster) */
static inline int32_t knob_accel(knob_accel_t *a, uint32_t now, int32_t s, int32_t steps)
{
    uint32_t n = (uint32_t)(s < 0 ? -s : s), per, m = 1, cap = steps > 64 ? 8u : 4u;
    if (!s)
        return 0;
    if (steps <= 32) {
        a->on = false;
        return s;
    }
    per = (now - a->ms) / n;
    if (!a->on || a->up != (s > 0) || per >= KA_GAP) {
        per = KA_GAP;                              /* a new turn, or the other way */
    } else if (a->per < KA_GAP) {
        uint32_t slow = per > a->per ? per : a->per;
        m = KA_RATE / (slow ? slow : 1u);
        m = m < 1u ? 1u : m > cap ? cap : m;
    }
    a->on = true;
    a->up = s > 0;
    a->ms = now;
    a->per = per;
    return s * (int32_t)m;
}
#endif
