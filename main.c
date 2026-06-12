#include <stdio.h>
#include <string.h>
#include <ncurses.h>
#include "config.h"
#include "render.h"
#include "game.h"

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