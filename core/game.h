#ifndef GAME_H
#define GAME_H 

#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>

#define MAX_QUESTIONS 20
#define MAX_OPTIONS   5
#define MAX_PLAYERS   6
#define MAX_TEXT      512

typedef struct {
    char text[MAX_TEXT];
    char options[MAX_OPTIONS][MAX_TEXT];
    int  correct_index;
} Question;

typedef struct {
    Question questions[MAX_QUESTIONS];
    int      question_count;
    int      player_count;
    int      scores[MAX_PLAYERS];
} GameState;


bool game_load_questions(GameState *state, const char *filename);


bool game_load_questions_from_stream(GameState *state, FILE *stream);


bool game_parse_questions_buffer(GameState *state, const char *buf, size_t size);


void game_init(GameState *state, int player_count);


bool game_submit_answer(GameState *state, int player, int question_idx, int answer_idx);


void game_free(GameState *state);

#endif /* GAME_H */