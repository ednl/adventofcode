/**
 * Advent of Code 2021
 * Day 4: Giant Squid
 * https://adventofcode.com/2021/day/4
 * By: E. Dronkert https://github.com/ednl
 *
 * Compile:
 *     cc -std=c17 -Wall -Wextra -pedantic 04.c
 * Enable timer:
 *     cc -O3 -march=native -mtune=native -DTIMER ../startstoptimer.c 04.c
 * Get minimum runtime from timer output in bash:
 *     m=99999999;for((i=0;i<20000;++i));do t=$(./a.out 2>&1 1>/dev/null|awk '{print $2}');((t<m))&&m=$t&&echo "$m ($i)";done
 * Minimum runtime measurements:
 *     Macbook Pro 2024 (M4 4.4 GHz) :  3.34 µs
 *     Mac Mini 2020 (M1 3.2 GHz)    :  5.30 µs
 *     Raspberry Pi 5 (2.4 GHz)      : 15.7  µs
 */

#include <stdio.h>
#include <unistd.h>  // isatty, fileno
#include <stdint.h>  // uint8_t
#include <stdbool.h>
#ifdef TIMER
    #include <string.h>  // memset
    #include "../startstoptimer.h"
#endif

#define FNAME "../aocinput/2021-04-input.txt"
#define FSIZE (1<<13)  // 8192, needed for my input: 7890
static char input[FSIZE];

#define CALL 100  // numbers called
#define CARD 100  // number of bingo cards
#define SIZE 5    // bingo cards are 5x5
#define MULT 40   // each number called appears on how many cards max (my input: 13..37)

// Location of a number on a card by row/col
typedef struct pos {
    uint8_t card, row, col;
} Pos;

static uint8_t call[CALL];              // 100 numbers called
static uint8_t card[CARD][SIZE][SIZE];  // 100 bingo cards of size 5x5
static uint8_t markrow[CARD][SIZE];     // count of marked numbers for every 5 rows per card
static uint8_t markcol[CARD][SIZE];     // count of marked numbers for every 5 columns per card
static uint8_t mult[CALL];              // each number called is on how many cards ("multiplicity")
static Pos pos[CALL][MULT];             // all locations of called numbers
static bool bingo[CARD];                // did a card get bingo yet?

static int score(const int cardindex, const int lastdrawn)
{
    int sum = 0;
    for (int i = 0; i < SIZE; ++i)
        for (int j = 0; j < SIZE; ++j)
            sum += card[cardindex][i][j];  // marked numbers are zeroed out
    return sum * lastdrawn;
}

int main(void)
{
    if (isatty(fileno(stdin))) {
        FILE *f = fopen(FNAME, "rb");
        if (!f) { fputs("File not found: "FNAME"\n", stderr); return 1; }
        fread(input, 1, sizeof input, f);  // read single bytes until EOF
        fclose(f);
    } else
        fread(input, 1, sizeof input, stdin);  // read single bytes until EOF

    int part1 = 0, part2 = 0;

#ifdef TIMER
starttimer();
for (int TIMERLOOP = 0; TIMERLOOP < 1000; ++TIMERLOOP) {
    memset(mult, 0, sizeof mult);
    memset(markrow, 0, sizeof markrow);
    memset(markcol, 0, sizeof markcol);
    memset(bingo, 0, sizeof bingo);
#endif

    // Parse input
    const char *s = input;
    for (unsigned i = 0; i < CALL; ++s, ++i) {  // 100 numbers called, skip comma or newline
        unsigned num = 0;
        while (*s & 16)  // not comma or newline = digit
            num = num * 10 + (*s++ & 15);
        call[i] = num;
    }
    for (unsigned k = 0; k < CARD; ++k) {  // 100 bingo cards
        s++;  // skip blank line
        for (unsigned i = 0; i < SIZE; ++i)  // 5 rows
            for (unsigned j = 0; j < SIZE; s += 3, ++j) {  // 5 cols
                const unsigned num = (*s & 15) * 10 + (*(s + 1) & 15);  // ' '&15=0
                card[k][i][j] = num;
                pos[num][mult[num]++] = (Pos){k, i, j};
            }
    }

    // Call out numbers until all cards have bingo
    for (unsigned i = 0, bingocount = 0; bingocount < 100; ++i) {
        const unsigned num = call[i];  // current number called out
        const unsigned numcount = mult[num];  // not sure if compiler even needs this hint
        // On every card where this number appears, mark it zero dude
        for (unsigned j = 0; j < numcount; ++j) {
            const Pos *const p = &pos[num][j];  // convenience pointer
            const unsigned k = p->card;
            const unsigned r = p->row;
            const unsigned c = p->col;
            card[k][r][c] = 0;  // called numbers don't count in the score
            // Mark here, not in condition, to avoid boolean shortcircuit
            markrow[k][r]++;    // one more number called in this row
            markcol[k][c]++;    // one more number called in this column
            if (!bingo[k] && (markrow[k][r] == SIZE || markcol[k][c] == SIZE)) {
                bingo[k] = true;
                ++bingocount;
                if (bingocount == 1)
                    part1 = score(k, num);
                else if (bingocount == CARD)
                    part2 = score(k, num);
            }
        }
    }

#ifndef TIMER
    // Part 1: 28082
    // Part 2: 8224
    printf("%u\n%u\n", part1, part2);
#else
}
    const double LOOPTIME = stoptimer_us();
    printf("%u\n%u\n", part1, part2);
    fprintf(stderr, "Time: %.0f ns\n", LOOPTIME);  // 1000 loops: µs=ns
#endif
}
