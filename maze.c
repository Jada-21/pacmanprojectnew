#include <locale.h>
#include <wchar.h>
#include <ncurses.h>

#define HEIGHT 10
#define WIDTH 19

//1 index wide maze with walls and pellets
wchar_t maze[HEIGHT][WIDTH + 1] = {
    L"┌────────┬────────┐",
    L"│........│........│",
    L"│.────...│...────.│",
    L"│.................│",
    L"│..───.──┬─.───...│",
    L"│........│........│",
    L"│.────...│...────.│",
    L"│.................│",
    L"│........│........│",
    L"└────────┴────────┘"
};

int main(void) {
    setlocale(LC_ALL, ""); // needed for the emojis
    initscr();
    curs_set(0); //blinking cursor

    start_color(); 
    use_default_colors();  //Keeps terminals current background
    init_pair(1, COLOR_BLUE, -1); // blue for walls
    init_pair(2, COLOR_YELLOW, -1);  // yellow pellets

    //draws out maze
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (maze[i][j] == L'.') { //if its a pellet color it yellow
                attron(COLOR_PAIR(2));// pellets
                mvprintw(i, j, "%lc", maze[i][j]); //prints character
                attroff(COLOR_PAIR(2)); //turns off color pairs
            } else {
                attron(COLOR_PAIR(1)); // if it is not a pellet, its a wall so color it blue
                mvprintw(i, j, "%lc", maze[i][j]); //prints character
                attroff(COLOR_PAIR(1)); //turns off color pairs
            }
        }
    }

    // Draws the emoji 
    mvprintw(1, 1, "\U0001F63A");

    refresh();
    getch();
    endwin();

    return 0;
}
