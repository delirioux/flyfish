/* SPDX-License-Identifier: GPL-3.0-only */
/* The knobs' acceleration (firmware/src/knob_accel.h): slow turns exact, fast ones faster, no surprises between.
 *   cc -Ifirmware/src -o build/host/knob_accel_test tests/knob_accel_test.c && build/host/knob_accel_test */
#include <stdio.h>
#include "knob_accel.h"
static int checks, fails;
#define CHECK(c, ...) do { checks++; if (!(c)) { fails++; printf("FAIL %d: ", __LINE__); printf(__VA_ARGS__); printf("\n"); } } while (0)
static int32_t turn(knob_accel_t *a, uint32_t *t, int n, int dir, uint32_t ms, int32_t steps)
{
    int32_t sum = 0;
    for (int i = 0; i < n; ++i) {
        *t += ms;
        sum += knob_accel(a, *t, dir, steps);
    }
    return sum;
}
int main(void)
{
    static const uint32_t start[] = {0, 5000, 0xFFFFFFC0u};   /* (the last: the clock wraps during the turn) */
    for (int k = 0; k < 3; ++k) {
        for (uint32_t ms = 40; ms < 300; ms += 13) {
            knob_accel_t a = {0};
            uint32_t t = start[k];
            CHECK(turn(&a, &t, 50, 1, ms, 1000) == 50, "%u ms a detent: a step each", ms);
        }
        int32_t last = 1 << 20;
        for (uint32_t ms = 1; ms < 40; ++ms) {     /* never slower than a step, never past x8, faster is never less */
            knob_accel_t a = {0};
            uint32_t t = start[k];
            int32_t v = turn(&a, &t, 12, -1, ms, 160);
            CHECK(v <= -12 && v >= -(2 + 10 * 8), "%u ms: 12 detents move %d", ms, v);
            CHECK(-v <= last, "%u ms: further than a faster turn (%d, %d)", ms, -v, last);
            last = -v;
        }
        knob_accel_t a = {0};
        uint32_t t = start[k];
        CHECK(turn(&a, &t, 12, 1, 6, 160) == 2 + 10 * 8, "a flick: the first two single, then x8");
        CHECK(knob_accel(&a, t += 6, -1, 160) == -1, "the other way: a step");
        CHECK(knob_accel(&a, t += 6, -1, 160) == -1, "and the next");
        CHECK(knob_accel(&a, t += 6, -1, 160) == -8, "then faster again");
        CHECK(knob_accel(&a, t += 500, -1, 160) == -1, "after a rest: a step");
        CHECK(turn(&a, &t, 12, 1, 6, 50) == 2 + 10 * 4, "50 steps: x4 at most");
        CHECK(turn(&a, &t, 12, 1, 6, 32) == 12, "a short range: a step each");
        CHECK(turn(&a, &t, 12, 1, 6, 0) == 12, "a list: a step each");
        CHECK(knob_accel(&a, t, 0, 160) == 0, "no turn, no step");
        t += 500;
        CHECK(knob_accel(&a, t, 3, 160) == 3 && knob_accel(&a, t, 3, 160) == 3, "several detents in one read start single");
    }
    printf("knob_accel: %d checks, %d failed\n", checks, fails);
    return fails ? 1 : 0;
}
