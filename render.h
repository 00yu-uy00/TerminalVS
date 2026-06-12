#ifndef RENDER_H
#define RENDER_H
#include "types.h"

void show_title(int start_x, int start_y);
void draw_game_screen(int start_x, int start_y, Player *p, Bullet *bullets, int max_bullets, Enemy *enemies, int max_enemies);
#endif