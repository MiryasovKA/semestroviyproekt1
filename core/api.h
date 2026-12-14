#ifndef API_H
#define API_H

#include <lua.h>
#include "game.h"

void api_register(lua_State *L, GameState *state);
void platform_play_sound(int is_correct);
int  platform_getch(void);

#endif