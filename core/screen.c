#include "screen.h"
#include <string.h>
#include <stdio.h>

// Буфер экрана
static char buffer[SCREEN_HEIGHT][SCREEN_WIDTH + 1];

void screen_init(void) {
    screen_clear();
}

void screen_clear(void) {
    for (int y = 0; y < SCREEN_HEIGHT; y++) {
        memset(buffer[y], ' ', SCREEN_WIDTH);
        buffer[y][SCREEN_WIDTH] = '\0';
    }
}

void screen_putc(int x, int y, char c) {
    if (x >= 0 && x < SCREEN_WIDTH && y >= 0 && y < SCREEN_HEIGHT) {
        buffer[y][x] = c;
    }
}

void screen_print(int x, int y, const char *str) {
    int i = 0;
    while (str[i] != '\0' && x + i < SCREEN_WIDTH) {
        screen_putc(x + i, y, str[i]);
        i++;
    }
}

void screen_draw_box(int x, int y, int w, int h) {
    // Верхняя линия
    screen_putc(x, y, '+');
    for (int i = 1; i < w - 1; i++) screen_putc(x + i, y, '-');
    screen_putc(x + w - 1, y, '+');
    
    // Нижняя линия
    screen_putc(x, y + h - 1, '+');
    for (int i = 1; i < w - 1; i++) screen_putc(x + i, y + h - 1, '-');
    screen_putc(x + w - 1, y + h - 1, '+');
    
    // Боковые линии
    for (int i = 1; i < h - 1; i++) {
        screen_putc(x, y + i, '|');
        screen_putc(x + w - 1, y + i, '|'); // Возвращаем правую стенку
    }
}

// Эта функция будет реализована в platform/*.c
extern void platform_render(const char screen[SCREEN_HEIGHT][SCREEN_WIDTH + 1]);

void screen_render(void) {
    platform_render((const char (*)[SCREEN_WIDTH + 1])buffer);
}