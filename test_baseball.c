#include "baseball.h"
#include <stdio.h>
#include <stdlib.h>

#define CHECK(ok) do { if (!(ok)) { fprintf(stderr, "FAIL at line %d\n", __LINE__); return 1; } } while (0)

int main(void)
{
    const int answer[] = {3, 1, 7};
    int guess[DIGITS];
    Score s;
    CHECK(parse_guess("327\n", guess));
    s = score_guess(answer, guess);
    CHECK(s.strikes == 2 && s.balls == 0);
    CHECK(parse_guess("3 7 1", guess));
    s = score_guess(answer, guess);
    CHECK(s.strikes == 1 && s.balls == 2);
    CHECK(parse_guess("731", guess));
    s = score_guess(answer, guess);
    CHECK(s.strikes == 0 && s.balls == 3);
    CHECK(parse_guess("248", guess));
    s = score_guess(answer, guess);
    CHECK(s.strikes == 0 && s.balls == 0);
    CHECK(parse_guess("317", guess));
    s = score_guess(answer, guess);
    CHECK(s.strikes == 3 && s.balls == 0);
    CHECK(!parse_guess("331", guess) && !parse_guess("012", guess));
    CHECK(!parse_guess("12", guess) && !parse_guess("1234", guess));
    CHECK(!parse_guess("2a3", guess) && !parse_guess("\n", guess));
    srand(12);
    for (int i = 0; i < 1000; ++i) {
        make_answer(guess);
        CHECK(guess[0] >= 1 && guess[0] <= 9);
        CHECK(guess[1] >= 1 && guess[1] <= 9);
        CHECK(guess[2] >= 1 && guess[2] <= 9);
        CHECK(guess[0] != guess[1] && guess[0] != guess[2] && guess[1] != guess[2]);
    }
    puts("PASS: input validation, score cases, 1000 generated answers.");
    return 0;
}
