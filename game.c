#include <ncurses.h>
#include "game.h"
#include "types.h"
#include "render.h"
#include "config.h"

// ゲームのメインループ
void run_game(int start_x, int start_y){
    Player player = {
        .base = {
            .x = (float)(SCREEN_WIDTH / 2),
            .y = (float)(SCREEN_HEIGHT / 2),
            .hp = 100,
            .active = true,
            .symbol = '@'
        },
        .level = 1,
        .exp = 0,
        .next_level_exp = 300,
        .kill_count = 0
    };

    timeout(100);

    while(1){
        draw_game_screen(start_x, start_y, &player);

        int ch = getch();
        if(ch == 'q' || ch == 'Q'){
            break;
        }

        float next_x = player.base.x; // 移動先候補x
        float next_y = player.base.y; // 移動先候補y
        float speed = 1.0f;           // プレイヤーの移動スピード

        switch(ch){
            case KEY_UP:case 'w': case 'W': next_y -= speed;
            break;
            case KEY_DOWN:case 's': case 'S': next_y += speed;
            break;
            case KEY_LEFT:case 'a': case 'A': next_x -= speed;
            break;
            case KEY_RIGHT:case 'd': case 'D': next_x += speed;
            break;
        }

        if(next_x > 0.0f && next_x < (float)(SCREEN_WIDTH - 1)){
            player.base.x = next_x;
        }
        int field_bottom_y = SCREEN_HEIGHT - 6;
        if(next_y > 4.0f && next_y < (float)field_bottom_y){
            player.base.y = next_y;
        }
    }

    timeout(-1);
}