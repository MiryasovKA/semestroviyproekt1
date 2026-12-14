#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <lua.h>
#include <lauxlib.h>
#include <lualib.h>
#include "game.h"
#include "api.h"
#include "screen.h"

#ifdef _WIN32
#include <windows.h>
#include <conio.h>
#else
#include <unistd.h>
#include <termios.h>
#endif

void platform_render(const char screen[SCREEN_HEIGHT][SCREEN_WIDTH + 1]) {
    // Очистка экрана, зеленый фон, черный текст
    printf("\033[2J\033[H\033[42m\033[30m"); 
    for (int y = 0; y < SCREEN_HEIGHT; y++) {
        printf("%s\n", screen[y]);
    }
    fflush(stdout);
}

int platform_getch(void) {
#ifdef _WIN32
    return _getch();
#else
    struct termios oldt, newt;
    int ch;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    return ch;
#endif
}

void platform_play_sound(int is_correct) {
#ifdef _WIN32
    // Стандартный системный Beep
    if (is_correct) { 
        Beep(880, 100); 
        Beep(1046, 150); 
    } else { 
        Beep(220, 300); 
    }
#else
    // Для Linux/macOS оставляем системный bell
    printf("\a"); 
    fflush(stdout);
#endif
}

int main(int argc, char **argv) {
#ifdef _WIN32
    // Включаем UTF-8 и ANSI-коды для цветов
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    if (hOut != INVALID_HANDLE_VALUE) {
        DWORD dwMode = 0;
        if (GetConsoleMode(hOut, &dwMode)) {
            dwMode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
            SetConsoleMode(hOut, dwMode);
        }
    }
#endif

    int player_count = 1;
    if (argc > 1) {
        player_count = atoi(argv[1]);
    } else {
        printf("=== Computer Trivia Quiz (1991) ===\n");
        printf("Сколько игроков? (1-%d): ", MAX_PLAYERS);
        fflush(stdout);
        if (scanf("%d", &player_count) != 1) {
            player_count = 1;
        }
        int c; 
        while ((c = getchar()) != '\n' && c != EOF);
    }

    if (player_count < 1) player_count = 1;
    if (player_count > MAX_PLAYERS) player_count = MAX_PLAYERS;

    GameState state;
    memset(&state, 0, sizeof(state));
    game_init(&state, player_count);

    lua_State *L = luaL_newstate();
    if (L == NULL) {
        fprintf(stderr, "Не удалось создать Lua state\n");
        return 1;
    }
    
    luaL_openlibs(L);
    api_register(L, &state);

    if (luaL_dofile(L, "logic/quiz.lua") != LUA_OK) {
        fprintf(stderr, "Ошибка загрузки Lua: %s\n", lua_tostring(L, -1));
        lua_close(L);
        return 1;
    }

    lua_getglobal(L, "main");
    if (lua_pcall(L, 0, 0, 0) != LUA_OK) {
        fprintf(stderr, "Ошибка выполнения Lua: %s\n", lua_tostring(L, -1));
        lua_close(L);
        return 1;
    }

    lua_close(L);
    printf("\033[0m\n"); // Сброс цветов
    system("pause"); // Чтобы окно не закрывалось сразу после игры
    
    return 0;
}