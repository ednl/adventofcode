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
 *     Macbook Pro 2024 (M4 4.4 GHz) : 102 µs
 *     Mac Mini 2020 (M1 3.2 GHz)    : 175 µs
 *     Raspberry Pi 5 (2.4 GHz)      : 437 µs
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
#define BUTTON 9  // max number of buttons, needed for my input: 9
#define N1  1000  // max result part 1
#define N2 10000  // max result part 2
#define QSIZE (8192 + 1024)  // 9216, needed for my input: 18+8467

typedef enum fun {
    ADD, MUL, DIV, REP, OCT, BCK
} Fun;
typedef struct btn {
    uint16_t f;
    uint8_t a, b;
} Btn;
typedef struct queue {
    uint16_t x, len;
} Queue;

static char input[FSIZE];
static Btn button[BUTTON];
static Queue qdata[QSIZE];
static unsigned qhead, qtail;
static bool seen1[N1];
static bool seen2[N2];

// Replace digits a with b in decimal repr of x
static unsigned rep(unsigned x, const Btn btn)
{
    unsigned n = 0, p = 1;
    do {
        const unsigned d = x % 10;
        x /= 10;
        n += (d == btn.a ? btn.b : d) * p;
        p *= 10;
    } while (x);
    return n;
}

static unsigned press(const unsigned x, const Btn btn)
{
    switch (btn.f) {
        case ADD: return x * 10 + btn.a;
        case MUL: return x * btn.a;
        case DIV: return x / btn.a;
        case REP: return rep(x, btn);
        case OCT: return (x >> 12 & 7) * 10000U + (x >> 9 & 7) * 1000U + (x >> 6 & 7) * 100U + (x >> 3 & 7) * 10U + (x & 7);
        case BCK: return x / 10;
    }
    __builtin_unreachable();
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
    qhead = qtail = 0;
    memset(seen1, 0, sizeof seen1);
    memset(seen2, 0, sizeof seen2);
#endif

    unsigned n = 0;
    for (const char *s = input + 1; n < BUTTON; ++n) {
        uint16_t f = 0;
        uint8_t a = 0, b = 0;
        switch (*s) {
        case '*': f = MUL; a = *(s + 1) & 15; s += 5; break;
        case '/': f = DIV; a = *(s + 1) & 15; s += 5; break;
        case 'b': f = BCK; s += 7; break;
        case 'o': f = OCT; s += 6; break;
        default:  // digit
            a = *s & 15;
            if (*(s + 1) == ']') {
                f = ADD;
                s += 4;
            } else {
                f = REP;
                b = *(s + 3) & 15;
                s += 7;
            }
        }
        button[n] = (Btn){f, a, b};
    }

    part1 = 0;
    qdata[qhead++] = (Queue){0};
    seen1[0] = true;
    while (qtail < qhead) {
        const Queue q = qdata[qtail++];
        for (unsigned i = 0; i < n; ++i) {
            unsigned next = press(q.x, button[i]);
            next = next < N1 ? next : 0;
            qdata[qhead] = (Queue){next, q.len + 1};
            qhead += !(q.len & 2) * !seen1[next];
            part1 += next * !seen1[next];
            seen1[next] = true;
        }
    }

    part2 = 0;
    qhead = qtail = 0;
    qdata[qhead++] = (Queue){0};
    seen2[0] = true;
    while (qtail < qhead) {
        const Queue q = qdata[qtail++];
        for (unsigned i = 0; i < n; ++i) {
            unsigned next = press(q.x, button[i]);
            next = next < N2 ? next : 0;
            qdata[qhead] = (Queue){next, 0};
            qhead += !seen2[next];
            part2 += next * !seen2[next];
            seen2[next] = true;
        }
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
