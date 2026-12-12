#ifndef BASEBALL_H
#define BASEBALL_H

#define DIGITS 3
#define MAX_ATTEMPTS 9

typedef struct {
    int strikes;
    int balls;
} Score;

void make_answer(int answer[DIGITS]);
int parse_guess(const char *line, int guess[DIGITS]);
Score score_guess(const int answer[DIGITS], const int guess[DIGITS]);

#endif
