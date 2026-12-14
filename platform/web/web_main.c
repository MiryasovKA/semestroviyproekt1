#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <emscripten.h>
#include <lua.h>
#include <lauxlib.h>
#include <lualib.h>
#include "game.h"
#include "api.h"
#include "screen.h"

static GameState  g_state;

void platform_render(const char screen[SCREEN_HEIGHT][SCREEN_WIDTH + 1]) {
    char full_text[SCREEN_HEIGHT * (SCREEN_WIDTH + 2)];
    int pos = 0;
    for (int y = 0; y < SCREEN_HEIGHT; y++) {
        int len = strlen(screen[y]);
        memcpy(full_text + pos, screen[y], len);
        pos += len;
        full_text[pos++] = '\n';
    }
    full_text[pos] = '\0';

    EM_ASM({
        var text = UTF8ToString($0);
        document.getElementById('output').innerText = text;
    }, full_text);
}

int platform_getch(void) {
    int key = 0;
    while (key == 0) {
        key = EM_ASM_INT({ return window.lastKey || 0; });
        if (key == 0) {
            emscripten_sleep(20); 
        }
    }
    EM_ASM({ window.lastKey = 0; });
    return key;
}

EM_JS(void, play_sound_js, (int is_correct), {
    try {
        if (!window.audioCtx) window.audioCtx = new (window.AudioContext || window.webkitAudioContext)();
        var ctx = window.audioCtx;
        if (ctx.state === 'suspended') ctx.resume();
        var osc = ctx.createOscillator();
        var gain = ctx.createGain();
        osc.connect(gain); gain.connect(ctx.destination);
        gain.gain.setValueAtTime(0.1, ctx.currentTime);
        gain.gain.exponentialRampToValueAtTime(0.01, ctx.currentTime + 0.3);
        if (is_correct) {
            osc.frequency.setValueAtTime(880, ctx.currentTime);
            osc.frequency.setValueAtTime(1046, ctx.currentTime + 0.1);
            osc.type = 'square';
        } else {
            osc.frequency.setValueAtTime(220, ctx.currentTime);
            osc.type = 'sawtooth';
        }
        osc.start(); osc.stop(ctx.currentTime + 0.3);
    } catch (e) { console.error(e); }
});

void platform_play_sound(int is_correct) {
    play_sound_js(is_correct);
}

int main(void) {
    memset(&g_state, 0, sizeof(g_state));

    EM_ASM({
        var out = document.getElementById('output');
        if (out) out.textContent = "";
    });

    int players = EM_ASM_INT({
        var p = prompt("Сколько игроков? (1-6)", "1");
        return parseInt(p) || 1;
    });
    
    if (players < 1) players = 1;
    if (players > 6) players = 6;

    game_init(&g_state, players);

    lua_State *L = luaL_newstate();
    luaL_openlibs(L);
    api_register(L, &g_state);

    if (luaL_dofile(L, "/logic/quiz.lua") != LUA_OK) {
        const char *err = lua_tostring(L, -1);
        EM_ASM({
            document.getElementById('output').innerText = "Lua Error: " + UTF8ToString($0);
        }, err);
        return 1;
    }

    lua_getglobal(L, "main");
    lua_pcall(L, 0, 0, 0);
    lua_close(L);
    return 0;
}