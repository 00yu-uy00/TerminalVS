#include <ncurses.h>
#include "render.h"
#include "config.h"

// タイトル画面表示
void show_title(int start_x, int start_y){
    clear();

    // 枠表示
    for(int x = 0; x < SCREEN_WIDTH; x++){
        mvaddch(start_y, start_x + x, '#');
        mvaddch(start_y + SCREEN_HEIGHT - 1, start_x + x, '#');
    }
    for(int y = 0; y < SCREEN_HEIGHT; y++){
        mvaddch(start_y + y, start_x, '#');
        mvaddch(start_y + y, start_x + SCREEN_WIDTH - 1, '#');
    }

    // タイトル画面表示
    mvprintw(start_y + 5, start_x + 10, "========================================");
    mvprintw(start_y + 6, start_x + 10, "          SURVIVOR - 2D ROGUELIKE       ");
    mvprintw(start_y + 7, start_x + 10, "========================================");
    mvprintw(start_y + 15, start_x + 30, "1. START");
    mvprintw(start_y + 17, start_x + 30, "2. RANKING");
    mvprintw(start_y + 19, start_x + 30, "3. HELP");
    mvprintw(start_y + 21, start_x + 30, "0. EXIT");
    mvprintw(start_y + 25, start_x + 10, "----------------------------------------");
    mvprintw(start_y + 28, start_x + 15, "Enter number: ");

    refresh();
}

// ゲーム中のUI表示
void draw_game_screen(int start_x, int start_y, Player *p, Bullet *bullets, int max_bullets, Enemy *enemies, int max_enemies){
    clear();

    char hp_bar[21] = "----------";
    int hp_segments = p->base.hp / 10;
    for(int i = 0; i < 10; i++){
        if(i < hp_segments) hp_bar[i] = '#';
        else hp_bar[i] = '-';
    }

    mvprintw(start_y + 1, start_x + 2, "TIME: 00:00 |");
    mvprintw(start_y + 2, start_x + 2, "LV: %d | HP: [%s] (%d/100)", p->level, hp_bar, p->base.hp);
    for(int x = 1; x < SCREEN_WIDTH - 1; x++){
        mvaddch(start_y + 4, start_x + x, '-');
    }
    int field_bottom_y = SCREEN_HEIGHT - 6; 
    for(int x = 1; x < SCREEN_WIDTH - 1; x++) {
        mvaddch(start_y + field_bottom_y, start_x + x, '-');
    }
    for(int y = 0; y < SCREEN_HEIGHT; y++) {
        mvaddch(start_y + y, start_x, '|');
        mvaddch(start_y + y, start_x + SCREEN_WIDTH - 1, '|');
    }
    mvprintw(start_y + field_bottom_y + 1, start_x + 2, "EXP:");
    mvprintw(start_y + field_bottom_y + 2, start_x + 2, "[====================--------------------]");
    mvprintw(start_y + field_bottom_y + 4, start_x + 2, "Press Q to return to title");
    if(p->base.active){
        mvaddch(start_y + (int)p->base.y, start_x + (int)p->base.x, p->base.symbol);
    }
    for(int i = 0; i < max_bullets; i++){
        if(bullets[i].base.active){
            mvaddch(start_y + (int)bullets[i].base.y, start_x + (int)bullets[i].base.x, bullets[i].base.symbol);
        }
    }
    for(int i = 0; i < max_enemies; i++){
        if(enemies[i].base.active){
            mvaddch(start_y + (int)enemies[i].base.y, start_x + (int)enemies[i].base.x, enemies[i].base.symbol);
        }
    }

    refresh();
}