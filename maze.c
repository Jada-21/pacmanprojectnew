#include <stdio.h>
#include <locale.h>
#include <ncurses.h>

#define HEIGHT 10
#define WIDTH 64

char maze[HEIGHT][WIDTH + 1] = {
    "┌────────┬────────┐",
    "│........│........│",
    "│.────...│...────.│",
    "│.................│",
    "│..───.──┬─.───...│",
    "│........│........│",
    "│.────...│...────.│",
    "│.................│",
    "│........│........│",
    "└────────┴────────┘"
};

int main(void) {
    setlocale(LC_ALL, ""); 
    initscr();
    curs_set(0);       


    for (int i = 0; i < HEIGHT; i++) {
        mvprintw(i, 0, "%s", maze[i]);
    }


    mvprintw(1, 1, "\U0001F63A");

    refresh(); 
    getch();   
    endwin();

    return 0;
}