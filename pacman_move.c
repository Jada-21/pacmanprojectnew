#include <ncurses.h>
#include <locale.h>
#include <stdio.h>
//use gcc pacman_move.c -lncursesw -o move && ./move to compile this file

int main() {
    int y = 10, x = 10; //initial points in the therminal
    char key;           //input keys
    char kitty[] = {"\U0001f63a"};

    setlocale(LC_ALL, "");//emoji handler
    initscr();            //starts curses
    cbreak();             //disable line buffering
    noecho();             //stops echo of the input characters
    curs_set(0);          //hides the cursor
    keypad(stdscr, TRUE); //keypad support

    //mvprintw(1, 1, "\U0001f63a");

    move(y, x);
    addstr(kitty);
    refresh();//adds initial emoji to x, y coord

    while ((key = getch()) != 'x') {
        move(y, x);
        addstr(" ");//erase old position
        
        switch (key) {
            case 'w':    if (y > 0) y--; break;
            case 's':  if (y < LINES - 1) y++; break;
            case 'a':  if (x > 0) x--; break;
            case 'd': if (x < COLS - 1) x++; break;
            default: continue;
        }//update coordinates based on input

        move(y, x);
        addstr(kitty);
        refresh();
        //redraw emoji at new x and y coord
    }

    curs_set(1);
    endwin();   //end curses mode
    return 0;
}   
