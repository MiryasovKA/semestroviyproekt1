#include <assert.h>
#include <string.h>
#include <stdio.h>
#include "game.h"

static void test_parse_simple(void)
{
    const char *buf = "Q1?|A|B|C|D|E|2\nQ2?|A|B|C|D|E|0\n";
    GameState st;
    memset(&st, 0, sizeof(st));
    game_init(&st, 1);

    assert(game_parse_questions_buffer(&st, buf, strlen(buf)));
    assert(st.question_count == 2);
    assert(strcmp(st.questions[0].text, "Q1?") == 0);
    assert(strcmp(st.questions[0].options[0], "A") == 0);
    assert(strcmp(st.questions[0].options[4], "E") == 0);
    assert(st.questions[0].correct_index == 2);
    assert(st.questions[1].correct_index == 0);
}

static void test_submit_answer(void)
{
    const char *buf = "Q1?|A|B|C|D|E|2\n";
    GameState st;
    memset(&st, 0, sizeof(st));
    game_init(&st, 2);
    assert(game_parse_questions_buffer(&st, buf, strlen(buf)));

    assert(game_submit_answer(&st, 0, 0, 2) == true);
    assert(st.scores[0] == 1);
    assert(st.scores[1] == 0);

    assert(game_submit_answer(&st, 1, 0, 0) == false);
    assert(st.scores[1] == 0);

    assert(game_submit_answer(&st, 1, 0, 2) == true);
    assert(st.scores[1] == 1);
}

static void test_invalid_inputs(void)
{
    const char *buf = "Q1?|A|B|C|D|E|2\n";
    GameState st;
    memset(&st, 0, sizeof(st));
    game_init(&st, 1);
    assert(game_parse_questions_buffer(&st, buf, strlen(buf)));

    assert(game_submit_answer(&st, 5,  0,  2) == false);
    assert(game_submit_answer(&st, 0, -1,  2) == false);
    assert(game_submit_answer(&st, 0,  5,  2) == false);
    assert(game_submit_answer(&st, 0,  0, -1) == false);
    assert(game_submit_answer(&st, 0,  0,  5) == false);
}

static void test_empty_input(void)
{
    GameState st;
    memset(&st, 0, sizeof(st));
    game_init(&st, 1);
    assert(game_parse_questions_buffer(&st, "", 0) == false);
    assert(st.question_count == 0);
}

static void test_incomplete_line(void)
{
    const char *buf = "Q1?|A|B\n";
    GameState st;
    memset(&st, 0, sizeof(st));
    game_init(&st, 1);
    assert(game_parse_questions_buffer(&st, buf, strlen(buf)) == false);
}

static void test_max_questions_limit(void)
{
    GameState st;
    memset(&st, 0, sizeof(st));
    game_init(&st, 1);

    char   buf[4096];
    size_t pos = 0;
    for (int i = 0; i < 25; i++) {
        pos += (size_t)snprintf(buf + pos, sizeof(buf) - pos,
                                "Q%d?|A|B|C|D|E|0\n", i);
    }
    assert(game_parse_questions_buffer(&st, buf, pos));
    assert(st.question_count == MAX_QUESTIONS);
}

static void test_player_count_clamp(void)
{
    GameState st;
    memset(&st, 0, sizeof(st));

    game_init(&st, 100);
    assert(st.player_count == MAX_PLAYERS);

    game_init(&st, -5);
    assert(st.player_count == 1);

    game_init(&st, 3);
    assert(st.player_count == 3);
}

static void test_load_from_file(void)
{
    GameState st;
    memset(&st, 0, sizeof(st));
    game_init(&st, 1);

    bool ok = game_load_questions(&st, "data/questions.txt");
    if (ok) {
        assert(st.question_count > 0);
        assert(st.question_count <= MAX_QUESTIONS);
    }
}

int main(void)
{
    test_parse_simple();
    test_submit_answer();
    test_invalid_inputs();
    test_empty_input();
    test_incomplete_line();
    test_max_questions_limit();
    test_player_count_clamp();
    test_load_from_file();
    printf("All tests passed!\n");
    return 0;
}