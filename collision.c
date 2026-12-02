#define _XOPEN_SOURCE_EXTENDED 1 //this allows wide character support
#include <wchar.h>// wide character handler
#include <locale.h>//needed for the emojis!
#include <ncurses.h>

#define ROWS 14
#define COLS 27

//gcc collision.c -lncursesw -o execute && ./execute       <<<---- to run

wchar_t maze[ROWS][COLS + 1] = {
    L"┌───────────┬───────────┐",
    L"│...........│...........│",
    L"│.┌───┐.┌─┐.│.┌─┐.┌───┐.│",
    L"│.└───┘.└─┘.│.└─┘.└───┘.│",
    L"│.......................│",
    L"│.┌───┐.┌──   ──┐.┌───┐.│",
    L"│.│   │.│       │.│   │.│",
    L"│.│   │.│       │.│   │.│",
    L"│.└───┘.└───────┘.└───┘.│",
    L"│.......................│",
    L"│.┌───┐.┌───────┐.┌───┐.│",
    L"│.└───┘.└───┬───┘.└───┘.│",
    L"│...........│...........│",
    L"└───────────┴───────────┘"
};

//function to handle collision with walls
int is_wall(int y, int x) {
    if (y < 0 || y >= ROWS || x < 0 || x >= COLS){
     return 1;
    }
    switch (maze[y][x]) {
        case L'│': case L'─':
        case L'┌': case L'┐':
        case L'└': case L'┘':
        case L'┬': case L'┴':
            return 1;
        default:
            return 0;
    }
}

/* Each tile is 2 screen columns: the tile char, then a filler char */
void draw_tile(int y, int x) {
    wchar_t c = maze[y][x];//compinsates for wide char for maze
    wchar_t f;
    if (c == L'┌' || c == L'─' || c == L'└' || c == L'┬' || c == L'┴') {
        f = L'─';
    } 
    else{
    f = L' ';
    }
    mvprintw(y, x * 2, "%lc%lc", c, f);//pellets get spaced out and there is the same ammount of space and the gaps are filled
    //filler is used to double space the map for better readility
}

int main(void) {
    setlocale(LC_ALL, "");
    initscr();
    cbreak();
    noecho();
    curs_set(0);
    keypad(stdscr, TRUE);//allows keyboard input

    //draws the maze
    for (int i = 0; i < ROWS; i++){
        for (int j = 0; j < COLS; j++){
            draw_tile(i, j);
        }
    }

    int y = 2, x = 1, key;//initializes the position of the cat and the key variable
    const char *cat = "😺";

    mvaddstr(y, x * 2, cat);
    refresh();
    
//MOVEMENT ----------------------------------------------------------------------
    while ((key = getch()) != 'x') {
        int newy = y, newx = x;//needed for collision detection

        switch (key) {
            case 'w': newy--; break;
            case 's': newy++; break;
            case 'a': newx--; break;
            case 'd': newx++; break;
            default: continue;
        }

        if (is_wall(newy, newx)) continue;

        draw_tile(y, x);//draws map with previous tile
        y = newy;
        x = newx;
        mvaddstr(y, x * 2, cat);
        refresh();
    }

    endwin();
    return 0;
}