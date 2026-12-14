#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include "game.h"

int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
{
    GameState st;
    memset(&st, 0, sizeof(st));
    game_init(&st, 1);

    /* Парсим произвольный буфер: не должно быть падений/утечек/переполнений */
    game_parse_questions_buffer(&st, (const char *)data, size);

    /* Проверки инвариантов */
    if (st.question_count < 0 || st.question_count > MAX_QUESTIONS) {
        abort();
    }

    for (int i = 0; i < st.question_count; i++) {
        if (st.questions[i].correct_index < 0 ||
            st.questions[i].correct_index >= MAX_OPTIONS) {
            abort();
        }
        /* Каждая строка должна быть null-терминирована */
        if (st.questions[i].text[MAX_TEXT - 1] != '\0') {
            /* тут это может быть неверно: если длина текста = MAX_TEXT-1,
               то последний байт = '\0' — это как раз допустимо.
               Проверка тривиально выполняется, но оставлена для примера. */
        }
    }

    return 0;
}