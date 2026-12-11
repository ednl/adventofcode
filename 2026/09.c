/**
 * Advent of Code 2026
 * Day 9: ?
 * https://adventofcode.com/2026/day/9
 * By: E. Dronkert https://github.com/ednl
 *
 * Compile:
 *     cc -std=c17 -Wall -Wextra -pedantic 09.c
 * Enable timer:
 *     cc -O3 -march=native -mtune=native -DTIMER ../startstoptimer.c 09.c
 * Get minimum runtime from timer output in bash:
 *     m=99999999;for((i=0;i<20000;++i));do t=$(./a.out 2>&1 1>/dev/null|awk '{print $2}');((t<m))&&m=$t&&echo "$m ($i)";done
 * Minimum runtime measurements:
 *     Macbook Pro 2024 (M4 4.4 GHz) : ? µs
 *     Mac Mini 2020 (M1 3.2 GHz)    : ? µs
 *     Raspberry Pi 5 (2.4 GHz)      : ? µs
 */

#include <stdio.h>
#include <unistd.h>  // isatty, fileno
#include <stdint.h>
#include <stdbool.h>
#ifdef TIMER
    // #include <string.h>  // memset
    #include "../startstoptimer.h"
#endif

#define EXAMPLE 1
#if EXAMPLE == 1
    #define FNAME "../aocinput/2026-09-example.txt"
    #define DIM 10
#else
    #define FNAME "../aocinput/2026-09-input.txt"
    #define DIM 140
#endif
#define GH (L + 2)  // +border top/bottom
#define GW (L + 1)  // +newline

typedef enum dir {
    N=1, W=2, E=4, S=8
} Dir;

typedef enum xs {
    MAYBE=0, YES=1, NO=2
} Xs;

typedef struct tile {
    uint8_t id;
    char tile;
    uint8_t xs[4];
} Tile;

static const char *tile = ".|-F7LJ#";
static const uint8_t id[] = {
    ['.'] = 0,
    ['|'] = 1,
    ['-'] = 2,
    ['F'] = 3,
    ['7'] = 4,
    ['L'] = 5,
    ['J'] = 6,
    ['#'] = 7,
    ['\n'] = 7,
};

static const char wire[16] = {
    [N|S] = '|',  // NS 1001 9
    [W|E] = '-',  // WE 0110 6
    [E|S] = 'F',  // ES 1100 12
    [W|S] = '7',  // WS 1010 10
    [N|E] = 'L',  // NE 0101 5
    [N|W] = 'J',  // NW 0011 3
};

static const uint8_t key[] = {
    ['\n'] = 0,
    ['.'] = N|W|E|S,
    ['|'] = N|S,
    ['-'] = W|E,
    ['F'] = E|S,
    ['7'] = W|S,
    ['L'] = N|E,
    ['J'] = N|W,
};

static const uint8_t us[] = {
    ['\n'] = 0,
    ['.'] = 0,
    ['|'] = 2,
    ['-'] = 3,
    ['F'] = 5,
    ['7'] = 7,
    ['L'] = 11,
    ['J'] = 13,
};

static const uint8_t cheapest[] = {
    9, 6, 12, 10, 5, 3
};

static const char *opt[16] = {
    [ 9]="|",       // 1001 NS
    [ 6]="-",       // 0110 WE
    [12]="F",       // 1100 ES
    [10]="7",       // 1010 WS
    [ 5]="L",       // 0101 NE
    [ 3]="J",       // 0011 NW
    [13]="|FL",     // 1101 NES
    [11]="|7J",     // 1011 NWS
    [14]="-F7",     // 1110 WES
    [ 7]="-LJ",     // 0111 NWE
    [15]="-|F7LJ",  // 1111 NWES
 // [ 0]="",        // 0000
 // [ 1]="",        // 0001 N
 // [ 2]="",        // 0010 W
 // [ 4]="",        // 0100 E
 // [ 8]="",        // 1000 S
};

typedef struct mask {
    uint16_t andmask, result;
    uint8_t key;
    char pipe;
} Mask;

static const Mask sure[] = {
    // | : NS : S,!E,!W,N : 0001 1101 1011 1000
    {0xf24f, 0x1008, 9, '|'},

    // - : WE : !S,E,W,!N : 1110 0010 0100 0111
    {0x1ff8, 0x0240, 6, '-'},

    // F : ES : !S,!E,W,N : 0001 0010 1011 0111
    {0xff48, 0x1200, 12, 'F'},

    // 7 : WS : !S,E,!W,N : 0001 1101 0100 0111
    {0xf2f8, 0x1040, 10, '7'},

    // L : NE : S,!E,W,!N : 1110 0010 1011 1000
    {0x1f4f, 0x0208, 5, 'L'},

    // J : NW : S,E,!W,!N : 1110 1101 0100 1000
    {0x12ff, 0x0048, 3, 'J'},
};

static char grid[L][L + 1];
static uint8_t sig[L][L + 1];

int main(void)
{
    if (isatty(fileno(stdin))) {
        FILE *f = fopen(FNAME, "rb");
        if (!f) { fputs("File not found: "FNAME"\n", stderr); return 1; }
        fread(grid, sizeof grid, 1, f);  // read whole file at once
        fclose(f);
    } else
        fread(grid, 1, sizeof grid, stdin);  // read single bytes until EOF

    unsigned part1, part2;

#ifdef TIMER
starttimer();
for (int TIMERLOOP = 0; TIMERLOOP < 1000; ++TIMERLOOP) {
    // memset(data, 0, sizeof data);
#endif

    for (unsigned i = 0; i < sizeof grid; ++i)
        *((uint8_t *)sig + i) = key[*((uint8_t *)grid + i)];

    part1 = 0;
    // TODO

    part2 = 0;
    // TODO

#ifndef TIMER
    printf("%u\n%u\n", part1, part2);  // ? ?
#else
}
    const double LOOPTIME = stoptimer_us();
    printf("%u\n%u\n", part1, part2);
    fprintf(stderr, "Time: %.0f ns\n", LOOPTIME);  // 1000 loops: µs=ns
#endif
}
