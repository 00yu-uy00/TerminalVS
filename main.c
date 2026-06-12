#include <stdio.h>
#include <string.h>
#include <ncurses.h>

#define SCREEN_WIDTH  80   // 幅
#define SCREEN_HEIGHT 40   // 高さ

// エンティティ共通構造
typedef struct
{
    float x, y;
    int hp;
    bool active;
    char symbol;
} Entity;

// プレイヤー構造
typedef struct {
    Entity base;
    int level;
    int exp;
    int next_level_exp;
    int kill_count;
} Player;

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
void draw_game_screen(int start_x, int start_y, Player *p){
    clear();

    mvprintw(start_y + 1, start_x + 2, "TIME: 00:00 |");
    mvprintw(start_y + 2, start_x + 2, "LV: %d | HP: [##########----------]", p->level);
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

    refresh();
}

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

int main(int argc, char *argv[]){
    // エラーチェック
    if(argc > 1 || (strstr(argv[0], "survivor") == NULL)){
        fprintf(stderr, "Error:'./survivor'と入力してエンターを押してください\n");
        return 1;
    }

    initscr();
    cbreak();
    noecho();
    keypad(stdscr, TRUE);

    while(1){
        int max_x, max_y;
        getmaxyx(stdscr, max_y, max_x);
        int start_x = (max_x - SCREEN_WIDTH) / 2;
        int start_y = (max_y - SCREEN_HEIGHT) / 2;

        show_title(start_x, start_y);

        int ch = getch();
        if(ch == '1'){
            run_game(start_x, start_y);
        }
        else if(ch == '2'){
            clear();
            mvprintw(10, 15, "--- RANKING (Top 10) ---");
            mvprintw(12, 15, "Coming soon...");
            mvprintw(15, 15, "(Press any key toback to menu)");
            refresh();
            getch();
        }
        else if(ch == '3'){
            clear();
            mvprintw(10, 15, "--- HELP ---");
            mvprintw(12, 15, "Move: Arrow keys or WASD");
            mvprintw(13, 15, "Attck: Automatic");
            mvprintw(15, 15, "(Press any key to back to menu)");
            refresh();
            getch();
        }
        else if(ch == '0'){
            break;
        }
    }

    endwin();

    return 0;
}