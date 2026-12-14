#include "api.h"
#include "screen.h"
#include <lauxlib.h>
#include <lualib.h>
#include <string.h>

static GameState *g_state = NULL;

static int l_load_questions(lua_State *L) {
    const char *filename = luaL_checkstring(L, 1);
    lua_pushboolean(L, game_load_questions(g_state, filename));
    return 1;
}

static int l_get_question_count(lua_State *L) {
    lua_pushinteger(L, g_state->question_count);
    return 1;
}

static int l_get_question_text(lua_State *L) {
    int idx = luaL_checkinteger(L, 1);
    lua_pushstring(L, (idx >= 0 && idx < g_state->question_count) ? g_state->questions[idx].text : "");
    return 1;
}

static int l_get_option(lua_State *L) {
    int q = luaL_checkinteger(L, 1);
    int o = luaL_checkinteger(L, 2);
    if (q >= 0 && q < g_state->question_count && o >= 0 && o < MAX_OPTIONS) {
        lua_pushstring(L, g_state->questions[q].options[o]);
    } else {
        lua_pushstring(L, "");
    }
    return 1;
}

static int l_submit_answer(lua_State *L) {
    int player = luaL_checkinteger(L, 1);
    int q = luaL_checkinteger(L, 2);
    int a = luaL_checkinteger(L, 3);
    bool correct = game_submit_answer(g_state, player, q, a);
    lua_pushboolean(L, correct);
    return 1;
}

static int l_get_score(lua_State *L) {
    int player = luaL_checkinteger(L, 1);
    lua_pushinteger(L, (player >= 0 && player < g_state->player_count) ? g_state->scores[player] : 0);
    return 1;
}

static int l_get_player_count(lua_State *L) {
    lua_pushinteger(L, g_state->player_count);
    return 1;
}

// --- Новые функции TUI ---

static int l_screen_clear(lua_State *L) {
    screen_clear();
    return 0;
}

static int l_screen_print(lua_State *L) {
    int x = luaL_checkinteger(L, 1);
    int y = luaL_checkinteger(L, 2);
    const char *text = luaL_checkstring(L, 3);
    screen_print(x, y, text);
    return 0;
}

static int l_screen_box(lua_State *L) {
    int x = luaL_checkinteger(L, 1);
    int y = luaL_checkinteger(L, 2);
    int w = luaL_checkinteger(L, 3);
    int h = luaL_checkinteger(L, 4);
    screen_draw_box(x, y, w, h);
    return 0;
}

static int l_screen_render(lua_State *L) {
    screen_render();
    return 0;
}

static int l_getch(lua_State *L) {
    int key = platform_getch();
    lua_pushinteger(L, key);
    return 1;
}

static int l_play_sound(lua_State *L) {
    int correct = lua_toboolean(L, 1);
    platform_play_sound(correct);
    return 0;
}

void api_register(lua_State *L, GameState *state) {
    g_state = state;
    lua_register(L, "load_questions",     l_load_questions);
    lua_register(L, "get_question_count", l_get_question_count);
    lua_register(L, "get_question_text",  l_get_question_text);
    lua_register(L, "get_option",         l_get_option);
    lua_register(L, "submit_answer",      l_submit_answer);
    lua_register(L, "get_score",          l_get_score);
    lua_register(L, "get_player_count",   l_get_player_count);
    
    lua_register(L, "screen_clear",       l_screen_clear);
    lua_register(L, "screen_print",       l_screen_print);
    lua_register(L, "screen_box",         l_screen_box);
    lua_register(L, "screen_render",      l_screen_render);
    lua_register(L, "getch",              l_getch);
    lua_register(L, "play_sound",         l_play_sound);
}