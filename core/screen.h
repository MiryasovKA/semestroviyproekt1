#ifndef SCREEN_H
#define SCREEN_H

#define SCREEN_WIDTH 100
#define SCREEN_HEIGHT 25

void screen_init(void);
void screen_clear(void);
void screen_putc(int x, int y, char c);
void screen_print(int x, int y, const char *str);
void screen_draw_box(int x, int y, int w, int h);
void screen_render(void);

#endif