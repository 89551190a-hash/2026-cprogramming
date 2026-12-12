#include "baseball.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

int main(void)
{
    int answer[DIGITS], guess[DIGITS];
    char line[64];
    srand((unsigned)time(NULL));
    make_answer(answer);

    puts("NUMBER BASEBALL");
    puts("Guess three different digits (1-9). Example: 123");
    puts("Strike = right digit and position; ball = right digit, wrong position.");
    for (int attempt = 1; attempt <= MAX_ATTEMPTS;) {
        printf("Attempt %d/%d >\n", attempt, MAX_ATTEMPTS);
        fflush(stdout);
        if (!fgets(line, sizeof line, stdin)) {
            puts("Game ended.");
            return 0;
        }
        if (strchr(line, '\n') == NULL && !feof(stdin)) {
            /* 초과 입력의 나머지를 읽어 다음 추측과 섞이지 않게 한다. */
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) {}
            puts("Invalid input: line too long.");
            continue;
        }
        if (!parse_guess(line, guess)) {
            puts("Invalid input: use three different digits from 1 to 9.");
            continue;
        }
        Score score = score_guess(answer, guess);
        if (score.strikes == 0 && score.balls == 0)
            puts("OUT (0 strike, 0 ball)");
        else
            printf("%d strike, %d ball\n", score.strikes, score.balls);
        if (score.strikes == DIGITS) {
            printf("You win! Solved in %d attempt(s).\n", attempt);
            return 0;
        }
        ++attempt;
    }
    printf("Game over. The answer was %d%d%d.\n", answer[0], answer[1], answer[2]);
    return 0;
}
