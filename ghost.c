#define _XOPEN_SOURCE_EXTENDED 1 //this allows wide character support
#include <wchar.h>// wide character handler
#include <locale.h>//needed for the emojis!
#include <ncurses.h>
#include <stdlib.h>

#define ROWS 14
#define COLS 27
#define DOG_SPEED 2//dog moves this many when the cat moves. 1 = same speed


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

int dist[ROWS][COLS];//array for distance away from cat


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

//each tile is 2 screen columns: the tile char, then a filler char 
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


/* step one tile toward the cat's coordinates, never into a wall */
void dog_step(int *gy, int *gx, int cat_y, int cat_x) {
    int sx = (cat_x > *gx) - (cat_x < *gx);   /* -1, 0, or 1 */
    int sy = (cat_y > *gy) - (cat_y < *gy);

    if (sx != 0 && !is_wall(*gy, *gx + sx))
        *gx += sx;                            /* try horizontal first */
    else if (sy != 0 && !is_wall(*gy + sy, *gx))
        *gy += sy;                            /* otherwise vertical */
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
    int gx = 12;
    int gy = 7;
    int turn = 0;
    const char *cat = "😺";
    const char *dog = "🐶";

    mvaddstr(y, x * 2, cat);
    mvaddstr(gy, gx * 2, dog);
    refresh();

    while ((key = getch()) != 'x') {
//MOVEMENT for CAT----------------------------------------------------------------------
        int newy = y, newx = x;//needed for collision detection
        switch (key) {
            case 'w': 
                newy--; 
                break;
            case 's': 
                newy++; 
                break;
            case 'a': 
                newx--; 
                break;
            case 'd': 
                newx++; 
                break;
            default: 
                continue;
        }
        if (is_wall(newy, newx)) 
            continue;
        draw_tile(y, x);//draws map with previous tile
        y = newy;
        x = newx;
        mvaddstr(y, x * 2, cat);
    

//MOVEMENT for DOG------------------------------------------------------------------------
        turn++;
        if (turn % DOG_SPEED == 0) {
            draw_tile(gy, gx);
            dog_step(&gy, &gx, y,x);
            mvaddstr(gy, gx * 2, dog);
        }

        if (gy == y && gx == x) {
            mvprintw(ROWS + 1, 0, "Caught! Press any key.");
            refresh();
            getch();
            break;
        }
        refresh();
    }

    endwin();
    return 0;
}