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
 *     Macbook Pro 2024 (M4 4.4 GHz) : 163 µs
 *     Mac Mini 2020 (M1 3.2 GHz)    : 283 µs
 *     Raspberry Pi 5 (2.4 GHz)      : 475 µs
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
#define FSIZE (1U<<6)  // 64, needed for my input: 50 (example: 34)
#define BUTTON 9  // max number of buttons, needed for my input: 9
#define N   1000  // max result part 1
#define N2 10000  // max result part 2
#define M      3  // max button presses part 1
#define QBITS 12  // needed for my input: (1<<12)=4096 > 2796
#define QSIZE (1U << QBITS)
#define QMASK (QSIZE - 1)

typedef enum fun {
    NOP, ADD, MUL, DIV, REP, OCT, BCK
} Fun;
typedef struct button {
    uint16_t fun;
    uint8_t a, b;
} Button;
typedef struct queue {
    uint16_t x, len;
} Queue;

static char input[FSIZE];
static Button button[BUTTON];
static Queue qdata[QSIZE];
static unsigned qhead, qtail;
static bool seen[N];
static bool seen2[N2];

// Assume queue is never full (needed for my input: 2796)
static void enq(const Queue val)
{
    qdata[qhead++] = val;
    qhead &= QMASK;
}

// Assume queue is never full, or else head==tail
static bool deq(Queue *const val)
{
    if (qhead == qtail)
        return false;
    *val = qdata[qtail++];
    qtail &= QMASK;
    return true;
}

// Replace digits a with b in decimal repr of x
static unsigned rep(unsigned x, const Button btn)
{
    if (!x)
        return btn.a ? 0 : btn.b;
    unsigned n = 0, p = 1;
    for (; x; p *= 10, x /= 10) {
        const unsigned d = x % 10;
        n += (d == btn.a ? btn.b : d) * p;
    }
    return n;
}

static unsigned oct(unsigned x)
{
    unsigned n = 0, p = 1;
    for (; x; p *= 10, x >>= 3)
        n += (x & 7) * p;
    return n;
}

static unsigned press(const unsigned x, const Button btn)
{
    switch (btn.fun) {
        case NOP: return x;
        case ADD: return x * 10 + btn.a;
        case MUL: return x * btn.a;
        case DIV: return x / btn.a;
        case REP: return rep(x, btn);
        case OCT: return oct(x);
        case BCK: return x / 10;
    }
    __builtin_unreachable();
}

static bool save(const unsigned x)
{
    if (x >= N || seen[x])
        return false;
    return (seen[x] = true);
}

static bool save2(const unsigned x)
{
    if (x >= N2 || seen2[x])
        return false;
    return (seen2[x] = true);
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
    memset(seen, 0, sizeof seen);
    memset(seen2, 0, sizeof seen2);
#endif

    unsigned n = 0;
    for (const char *s = input + 1; *s && n < BUTTON; ++n) {
        uint16_t f = NOP;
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
        button[n] = (Button){f, a, b};
    }

    part1 = 0;
    enq((Queue){0});
    save(0);
    for (Queue q; deq(&q); )
        for (unsigned i = 0; i < n; ++i) {
            const unsigned next = press(q.x, button[i]);
            if (next != q.x && save(next)) {
                part1 += next;
                if (q.len < (M - 1))
                    enq((Queue){next, q.len + 1});
            }
        }

    part2 = 0;
    enq((Queue){0});
    save2(0);
    for (Queue q; deq(&q); )
        for (unsigned i = 0; i < n; ++i) {
            const unsigned next = press(q.x, button[i]);
            if (next != q.x && save2(next)) {
                part2 += next;
                enq((Queue){next, 0});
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
