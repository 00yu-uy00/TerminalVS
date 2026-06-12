#include <ncurses.h>
#include "game.h"
#include "types.h"
#include "render.h"
#include "config.h"

// ゲームのメインループ
void run_game(int start_x, int start_y){
    // プレイヤーの初期状態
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
        .kill_count = 0,
        .face_dir = DIR_RIGHT
    };

    Bullet bullets[MAX_BULLETS];
    for(int i = 0; i < MAX_BULLETS; i++){
        bullets[i].base.active = false;
        bullets[i].base.symbol = '-';
    }

    int attack_timer = 0;
    timeout(100);

    while(1){
        draw_game_screen(start_x, start_y, &player, bullets, MAX_BULLETS);

        int ch = getch();
        if(ch == 'q' || ch == 'Q'){
            break;
        }

        float next_x = player.base.x; // 移動先候補x
        float next_y = player.base.y; // 移動先候補y
        float speed = 1.0f;           // プレイヤーの移動スピード

        switch(ch){
            case KEY_UP:case 'w': case 'W':
                next_y -= speed;
                player.face_dir = DIR_UP;
            break;
            case KEY_DOWN:case 's': case 'S':
                next_y += speed;
                player.face_dir = DIR_DOWN;
            break;
            case KEY_LEFT:case 'a': case 'A':
                next_x -= speed;
                player.face_dir = DIR_LEFT;
            break;
            case KEY_RIGHT:case 'd': case 'D':
                next_x += speed;
                player.face_dir = DIR_RIGHT;
            break;
        }

        if(next_x > 0.0f && next_x < (float)(SCREEN_WIDTH - 1)){
            player.base.x = next_x;
        }
        int field_bottom_y = SCREEN_HEIGHT - 6;
        if(next_y > 4.0f && next_y < (float)field_bottom_y){
            player.base.y = next_y;
        }

        attack_timer++;
        if(attack_timer >= 10){
            attack_timer = 0;
            for(int i = 0; i < MAX_BULLETS; i++){
                if(!bullets[i].base.active){
                    bullets[i].base.active = true;
                    bullets[i].base.x = player.base.x;
                    bullets[i].base.y = player.base.y;

                    float bullet_speed = 1.5f;
                    bullets[i].vx = 0.0f;
                    bullets[i].vy = 0.0f;

                    if(player.face_dir == DIR_UP){
                        bullets[i].vy = -bullet_speed;
                    }
                    if(player.face_dir == DIR_DOWN){
                        bullets[i].vy = bullet_speed;
                    }
                    if(player.face_dir == DIR_LEFT){
                        bullets[i].vx = -bullet_speed;
                    }
                    if(player.face_dir == DIR_RIGHT){
                        bullets[i].vx = bullet_speed;
                    }

                    break;
                }
            }
        }

        for(int i = 0; i < MAX_BULLETS; i++){
            if(bullets[i].base.active){
                bullets[i].base.x += bullets[i].vx;
                bullets[i].base.y += bullets[i].vy;

                if(bullets[i].base.x <= 0.0f || bullets[i].base.x >= (float)(SCREEN_WIDTH - 1) ||
                    bullets[i].base.y <= 4.0f || bullets[i].base.y >= (float)field_bottom_y){
                    bullets[i].base.active = false;
                    
                }
            }
        }
    }

    timeout(-1);
}