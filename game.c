#include <ncurses.h>
#include <stdlib.h>
#include <math.h>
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

    Enemy enemies[MAX_ENEMIES];
    for(int i = 0; i < MAX_ENEMIES; i++){
        enemies[i].base.active = false;
        enemies[i].base.symbol = 'k';
    }

    int attack_timer = 0;
    int enemy_spawn_timer = 0;
    int field_bottom_y = SCREEN_HEIGHT - 6;

    timeout(100);

    while(1){
        draw_game_screen(start_x, start_y, &player, bullets, MAX_BULLETS, enemies, MAX_ENEMIES);

        int ch = getch();
        if(ch == 'q' || ch == 'Q'){
            break;
        }

        // プレイヤー移動処理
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

        // 自動攻撃の処理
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

        // 弾の処理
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

        // 敵のスポーン処理
        enemy_spawn_timer++;
        if(enemy_spawn_timer >= 30){
            enemy_spawn_timer = 0;
            for(int i = 0; i < MAX_ENEMIES; i++){
                if(!enemies[i].base.active){
                    enemies[i].base.active = true;
                    enemies[i].base.hp = 10;
                    enemies[i].speed = 0.3f;

                    int side = rand() % 4;
                    if(side == 0){
                        enemies[i].base.x = (float)(1 + rand() % (SCREEN_WIDTH - 2));
                        enemies[i].base.y = 5.0f;
                    }
                    else if(side == 1){
                        enemies[i].base.x = (float)(1 + rand() % (SCREEN_WIDTH - 2));
                        enemies[i].base.y = (float)(field_bottom_y - 1);
                    }
                    else if(side == 2){
                        enemies[i].base.x = 1.0f;
                        enemies[i].base.y = (float)(5 + rand() % (field_bottom_y - 5));
                    }
                    else{
                        enemies[i].base.x = (float)(SCREEN_WIDTH - 2);
                        enemies[i].base.y = (float)(5 + rand() % (field_bottom_y - 5));
                    }
                    break;
                }
            }
        }

        // 弾と敵の当たり判定
        for(int i = 0; i < MAX_BULLETS; i++){
            for(int j = 0; j < MAX_ENEMIES; j++){
                if((int)bullets[i].base.x == (int)enemies[j].base.x && (int)bullets[i].base.y == (int)enemies[j].base.y){
                    bullets[i].base.active = false;
                    enemies[j].base.hp -= 10;
                    if(enemies[j].base.hp <= 0){
                        enemies[j].base.active = false;
                        player.kill_count++;
                    }
                    break;
                }
            }
        }

        // 敵の移動+衝突判定
        bool is_gameover = false;
        for(int i = 0; i < MAX_ENEMIES; i++){
            if(enemies[i].base.active){
                //反発処理
                for(int j = 0; j < MAX_ENEMIES; j++){
                    float rx = enemies[i].base.x - enemies[j].base.x;
                    float ry = enemies[i].base.y - enemies[j].base.y;
                    float r_dist = sqrtf(rx * rx + ry * ry);

                    if(r_dist < 1.2f){ 
                        if(r_dist < 0.1f){
                            enemies[i].base.x += ((rand() % 3) - 1) * 0.2f;
                            enemies[i].base.y += ((rand() % 3) - 1) * 0.2f;
                        }else{
                            enemies[i].base.x += (rx / r_dist) * 0.15f;
                            enemies[i].base.y += (ry / r_dist) * 0.15f;
                        }
                    }
                }
                // プレイヤーまでの方向の計算
                float dx = player.base.x - enemies[i].base.x;
                float dy = player.base.y - enemies[i].base.y;
                float distance = sqrtf(dx * dx + dy * dy);

                if(distance > 0.1f){
                    enemies[i].base.x += (dx / distance) * enemies[i].speed;
                    enemies[i].base.y += (dy / distance) * enemies[i].speed;
                }

                if(enemies[i].base.x < 1.0f){
                    enemies[i].base.x = 1.0f;
                }
                if(enemies[i].base.x > (float)(SCREEN_WIDTH - 2)){
                    enemies[i].base.x = (float)(SCREEN_WIDTH - 2);
                }
                if(enemies[i].base.y < 5.0f){
                    enemies[i].base.y = 5.0f;
                }
                if (enemies[i].base.y > (float)(field_bottom_y - 1)){
                    enemies[i].base.y = (float)(field_bottom_y - 1);
                }

                if((int)enemies[i].base.x == (int)player.base.x && (int)enemies[i].base.y == (int)player.base.y){
                    player.base.hp -= 10;
                    enemies[i].base.active = false;

                    if(player.base.hp < 0){
                        player.base.hp = 0;
                        is_gameover = true;
                    }
                }
            }
        }

        // ゲームオーバー処理
        if(is_gameover){
            draw_game_screen(start_x, start_y, &player, bullets, MAX_BULLETS, enemies, MAX_ENEMIES);
            int center_x = start_x + (SCREEN_WIDTH / 2);
            int center_y = start_y + (SCREEN_HEIGHT / 2);

            mvprintw(center_y - 1, center_x - 10, "********************");
            mvprintw(center_y, center_x - 10, "*    GAME OVER     *");
            mvprintw(center_y + 1, center_x - 10, "********************");
            mvprintw(center_y + 3, center_x - 14, "Press any key to return");
            refresh();

            timeout(-1);
            getch();
            break;
        }
    }

    timeout(-1);
}