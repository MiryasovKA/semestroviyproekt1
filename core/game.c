#include "game.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>



static bool parse_questions_from_memory(GameState *state, const char *buf, size_t size)
{
    state->question_count = 0;
    if (size == 0 || buf == NULL) {
        return false;
    }

    size_t pos = 0;
    while (pos < size && state->question_count < MAX_QUESTIONS) {

        size_t line_start = pos;
        while (pos < size && buf[pos] != '\n' && buf[pos] != '\r') {
            pos++;
        }
        size_t line_end = pos;


        while (pos < size && (buf[pos] == '\n' || buf[pos] == '\r')) {
            pos++;
        }

        if (line_end == line_start) {
            continue; 
        }

        Question *q = &state->questions[state->question_count];
        memset(q, 0, sizeof(*q));

        int    field       = 0;
        size_t field_start = line_start;
        bool   ok          = true;

        for (size_t i = line_start; i <= line_end && ok; i++) {
            if (i == line_end || buf[i] == '|') {
                size_t field_len = i - field_start;

                if (field == 0) {
                    if (field_len >= MAX_TEXT) {
                        field_len = MAX_TEXT - 1;
                    }
                    memcpy(q->text, buf + field_start, field_len);
                    q->text[field_len] = '\0';
                } else if (field >= 1 && field <= MAX_OPTIONS) {
                    if (field_len >= MAX_TEXT) {
                        field_len = MAX_TEXT - 1;
                    }
                    memcpy(q->options[field - 1], buf + field_start, field_len);
                    q->options[field - 1][field_len] = '\0';
                } else if (field == MAX_OPTIONS + 1) {
                    char tmp[16];
                    if (field_len >= sizeof(tmp)) {
                        field_len = sizeof(tmp) - 1;
                    }
                    memcpy(tmp, buf + field_start, field_len);
                    tmp[field_len] = '\0';
                    q->correct_index = atoi(tmp);
                } else {
                    ok = true;
                }

                field++;
                field_start = i + 1;
            }
        }

        if (field >= MAX_OPTIONS + 2) {
            if (q->correct_index < 0 || q->correct_index >= MAX_OPTIONS) {
                q->correct_index = 0;
            }
            state->question_count++;
        }
    }

    return state->question_count > 0;
}

bool game_parse_questions_buffer(GameState *state, const char *buf, size_t size)
{
    return parse_questions_from_memory(state, buf, size);
}


bool game_load_questions_from_stream(GameState *state, FILE *stream)
{
    if (stream == NULL) {
        return false;
    }

    char  *buf = NULL;
    size_t cap = 0;
    size_t len = 0;

    char   chunk[1024];
    size_t n;
    while ((n = fread(chunk, 1, sizeof(chunk), stream)) > 0) {
        if (len + n > cap) {
            size_t new_cap = (cap == 0) ? 4096 : cap * 2;
            while (new_cap < len + n) {
                new_cap *= 2;
            }
            char *new_buf = (char *)realloc(buf, new_cap);
            if (new_buf == NULL) {
                free(buf);
                return false;
            }
            buf = new_buf;
            cap = new_cap;
        }
        memcpy(buf + len, chunk, n);
        len += n;
    }

    bool ok = parse_questions_from_memory(state, buf, len);
    free(buf);
    return ok;
}

bool game_load_questions(GameState *state, const char *filename)
{
    FILE *f = fopen(filename, "r");
    if (f == NULL) {
        return false;
    }
    bool ok = game_load_questions_from_stream(state, f);
    fclose(f);
    return ok;
}

void game_init(GameState *state, int player_count)
{
    if (player_count < 1) {
        player_count = 1;
    }
    if (player_count > MAX_PLAYERS) {
        player_count = MAX_PLAYERS;
    }
    state->player_count   = player_count;
    state->question_count = 0;
    memset(state->scores, 0, sizeof(state->scores));
}

bool game_submit_answer(GameState *state, int player, int question_idx, int answer_idx)
{
    if (player < 0 || player >= state->player_count) {
        return false;
    }
    if (question_idx < 0 || question_idx >= state->question_count) {
        return false;
    }
    if (answer_idx < 0 || answer_idx >= MAX_OPTIONS) {
        return false;
    }

    bool correct = (answer_idx == state->questions[question_idx].correct_index);
    if (correct) {
        state->scores[player]++;
    }
    return correct;
}

void game_free(GameState *state)
{
    (void)state;
}