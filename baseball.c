#include "baseball.h"
#include <ctype.h>
#include <stdlib.h>

void make_answer(int answer[DIGITS])
{
    int available[9] = {1, 2, 3, 4, 5, 6, 7, 8, 9};
    for (int i = 0; i < DIGITS; ++i) {
        /* 이미 뽑은 숫자를 앞으로 보내 다음 추첨에서 제외한다. */
        int j = i + rand() % (9 - i);
        int saved = available[i];
        available[i] = available[j];
        available[j] = saved;
        answer[i] = available[i];
    }
}

int parse_guess(const char *line, int guess[DIGITS])
{
    int used[10] = {0};
    int count = 0;
    while (*line != '\0') {
        unsigned char ch = (unsigned char)*line++;
        if (isspace(ch))
            continue;
        if (ch < '1' || ch > '9' || count == DIGITS || used[ch - '0'])
            return 0;
        used[ch - '0'] = 1;
        guess[count++] = ch - '0';
    }
    return count == DIGITS;
}

Score score_guess(const int answer[DIGITS], const int guess[DIGITS])
{
    Score score = {0, 0};
    for (int i = 0; i < DIGITS; ++i) {
        if (answer[i] == guess[i]) {
            ++score.strikes;
        } else {
            for (int j = 0; j < DIGITS; ++j) {
                if (guess[i] == answer[j]) {
                    ++score.balls;
                    break;
                }
            }
        }
    }
    return score;
}
