#include <stdio.h>
#include <string.h>
#include <ncurses.h>

#define SCREEN_WIDTH  80   // 幅
#define SCREEN_HEIGHT 40   // 高さ

// タイトル画面表示
void show_menu(){
    int max_x, max_y;
    getmaxyx(stdscr, max_y, max_x);
    int start_x = (max_x - SCREEN_WIDTH) / 2;
    int start_y = (max_y - SCREEN_HEIGHT) / 2;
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

    int choice = -1;
    while(1){
        show_menu();
        int ch = getch();
        if(ch == '1'){
            clear();
            mvprintw(10, 15, "GAME START!");
            refresh();
            getch();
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