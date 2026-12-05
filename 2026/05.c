/**
 * Advent of Code 2026
 * Day 5: Rhythmic Factory
 * https://adventofcode.com/2026/day/5
 * By: E. Dronkert https://github.com/ednl
 *
 * Compile:
 *     cc -std=c17 -Wall -Wextra -pedantic 05.c
 * Enable timer:
 *     cc -O3 -march=native -mtune=native -DTIMER ../startstoptimer.c 05.c
 * Get minimum runtime from timer output in bash:
 *     m=99999999;for((i=0;i<20000;++i));do t=$(./a.out 2>&1 1>/dev/null|awk '{print $2}');((t<m))&&m=$t&&echo "$m ($i)";done
 * Minimum runtime measurements:
 *     Macbook Pro 2024 (M4 4.4 GHz) :  85.3 µs
 *     Mac Mini 2020 (M1 3.2 GHz)    : 142   µs
 *     Raspberry Pi 5 (2.4 GHz)      : 329   µs
 */

#include <stdio.h>
#include <unistd.h>  // isatty, fileno
#include <stdint.h>  // uint16_t, uint8_t
#include <stdbool.h>
#ifdef TIMER
    #include <string.h>  // memset
    #include "../startstoptimer.h"
#endif

#define FNAME "../aocinput/2026-05-input.txt"
#define FSIZE (1U<<6)  // 64, needed for my input: 50
#define BUTTON 9  // number of buttons
#define N1  1000  // max+1 result part 1
#define N2 10000  // max+1 result part 2
#define QSIZE (8192 + 1024)  // 9216, needed for my input: 18+8467

typedef struct queue {
    uint16_t val, len;
} Queue;

static char input[FSIZE];
static Queue qdata[QSIZE];
static bool seen1[N1];
static bool seen2[N2];
static unsigned tr[BUTTON][N2];  // translate every value through every button

// Replace digits a with b in decimal repr of x, branchless
// https://github.com/maneatingape/advent-of-code-rust/blob/main/src/year2026/day05.rs
static unsigned rep(unsigned val, const unsigned a, const unsigned b)
{
    const unsigned d0 =  val % 10;
    const unsigned d1 = (val / 10) % 10;
    const unsigned d2 = (val / 100) % 10;
    const unsigned d3 = (val / 1000) % 10;
    const unsigned delta = (d0 == a)
        + 10 * (d1 == a && val >= 10)
        + 100 * (d2 == a && val >= 100)
        + 1000 * (d3 == a && val >= 1000);
    return val + delta * (b - a);
}

int main(void)
{
    if (isatty(fileno(stdin))) {
        FILE *f = fopen(FNAME, "rb");
        if (!f) { fputs("File not found: "FNAME"\n", stderr); return 1; }
        fread(input, 1, sizeof input, f);  // read single bytes until EOF
        fclose(f);
    } else
        // Read input or example file from pipe or redirected stdin
        fread(input, 1, sizeof input, stdin);  // read single bytes until EOF

    unsigned part1, part2;

#ifdef TIMER
starttimer();
for (int TIMERLOOP = 0; TIMERLOOP < 1000; ++TIMERLOOP) {
    memset(seen1, 0, sizeof seen1);
    memset(seen2, 0, sizeof seen2);
#endif

    const char *s = input + 1;
    for (unsigned i = 0; i < BUTTON; ++i)
        switch (*s) {
            case '*':
                {
                    const unsigned a = *(s + 1) & 15;
                    for (unsigned j = 0; j < N2; ++j)
                        tr[i][j] = j * a;
                }
                s += 5;
                break;
            case '/':
                {
                    const unsigned a = *(s + 1) & 15;
                    for (unsigned j = 0; j < N2; ++j)
                        tr[i][j] = j / a;
                }
                s += 5;
                break;
            case 'b':
                for (unsigned j = 0; j < N2; ++j)
                    tr[i][j] = j / 10;
                s += 7;
                break;
            case 'o':
                for (unsigned j = 0; j < N2; ++j)
                    tr[i][j] = (j & 7)
                        + (j >> 3 & 7) * 10U
                        + (j >> 6 & 7) * 100U
                        + (j >> 9 & 7) * 1000U
                        + (j >> 12 & 7) * 10000U;
                s += 6;
                break;
            default:  // digit
                {
                    const unsigned a = *s & 15;
                    if (*(s + 1) == ']') {
                        for (unsigned j = 0; j < N2; ++j)
                            tr[i][j] = j * 10 + a;
                        s += 4;
                    } else {
                        const unsigned b = *(s + 3) & 15;
                        for (unsigned j = 0; j < N2; ++j)
                            tr[i][j] = rep(j, a, b);
                        s += 7;
                    }
                }
        }

    part1 = 0;
    Queue *head = qdata, *tail = qdata;
    *head++ = (Queue){0};
    seen1[0] = true;
    for (; tail != head; ++tail)
        for (unsigned i = 0; i < BUTTON; ++i) {
            unsigned next = tr[i][tail->val];
            next = next < N1 ? next : 0;
            *head = (Queue){next, tail->len + 1};
            head += !(tail->len & 2) * !seen1[next];
            part1 += next * !seen1[next];
            seen1[next] = true;
        }

    part2 = 0;
    head = tail = qdata;
    *head++ = (Queue){0};
    seen2[0] = true;
    for (; tail != head; ++tail)
        for (unsigned i = 0; i < BUTTON; ++i) {
            unsigned next = tr[i][tail->val];
            next = next < N2 ? next : 0;
            *head = (Queue){next, 0};
            head += !seen2[next];
            part2 += next * !seen2[next];
            seen2[next] = true;
        }

#ifndef TIMER
    printf("%u\n%u\n", part1, part2);  // 21505 39105514
#else
}
    const double LOOPTIME = stoptimer_us();
    printf("%u\n%u\n", part1, part2);
    fprintf(stderr, "Time: %.0f ns\n", LOOPTIME);  // 1000 loops: µs=ns
#endif
}
