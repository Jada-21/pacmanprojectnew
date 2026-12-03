#define _XOPEN_SOURCE_EXTENDED 1 //this allows wide character support
#include <wchar.h>// wide character handler
#include <locale.h>//needed for  emojis!
#include <ncurses.h>
#include <time.h>
#include <stdlib.h>

#define ROWS 20
#define COLS 20
#define POWERPELLET 4 //number of power ups to spawn
#define HEART L'♥' //heart symbol for power up

//gcc collision.c -lncursesw -o execute && ./execute       <<<---- to run

wchar_t maze[ROWS][COLS + 1] = {
    L"┌──────────────────┐",
    L"│ ................ │",
    L"│.┌──┐.┌────┐.┌──┐.│",
    L"│.└──┘.└────┘.└──┘.│",
    L"│..................│",
    L"│.┌──┐.┌┐..┌┐.┌──┐.│",
    L"│.└──┘.││..││.└──┘.│",
    L"│......││..││......│",
    L"│.┌──┐.└┘..└┘.┌──┐.│",
    L"│.│  │.┌─  ─┐.│  │.│",
    L"│.└──┘.│    │.└──┘.│",
    L"│......│    │......│",
    L"│.┌──┐.└────┘.┌──┐.│",
    L"│.└──┘........└──┘.│",
    L"│.┌───┐......┌───┐.│",
    L"│.└───┘..┌┐..└───┘.│",
    L"│.┌──┐...││...┌──┐.│",
    L"│.└──┘..┌┘└┐..└──┘.│",
    L"│..................│",
    L"└──────────────────┘"
};

int has_pellets_left(void) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (maze[i][j] == L'.' || maze[i][j] == HEART) {
                return 1; // still pellets / hearts left
            }
        }
    }
    return 0; // all eaten 
}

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
void draw_tile(int y, int x, int powered) {
    wchar_t c = maze[y][x];//compinsates for wide char for maze
    wchar_t f; //filler char for spacing out the maze
    if (c == L'┌' || c == L'─' || c == L'└' || c == L'┬' || c == L'┴') {
        f = L'─';
    } 
    else{
    f = L' '; 
    }
    int color = 1; //colors blue 
    if (powered) color = 3; //colors pellets red for whole aaze 
    else {
        if (c == L'.') color = 2; // yellow pellets
        else if (c == HEART) color = 3; // red hearts
    }

    attron(COLOR_PAIR(color));
    mvprintw(y, x * 2, "%lc%lc", c, f);//pellets get spaced out and there is the same ammount of space and the gaps are filled
    //filler is used to double space the map for better readility
    attroff(COLOR_PAIR(color));

}

void draw_maze(int powered) { //draws the maze and colors the pellets red when powered up
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            draw_tile(i, j, powered); 
        }
    }
}

void spawnpowerups(void) { //spawns heart power ups 
    int spawn = 0;
    while (spawn < POWERPELLET) { //while there are still power ups to spawn
        int x = rand() % ROWS; //random x position in the maze
        int y = rand() % COLS;  //random y position in the maze
        if (maze[x][y] == L'.' && !(y == 1 && x == 1)) { //if the random position = pellet, replace with power up
            maze[x][y] = HEART;
            spawn++;
        }
    }
}
void game_info(int score, time_t power_end) { //displays game info at the bottom of the maze
    
    int remaining = (int)(power_end - time(NULL)); //calculates remaining time for power up

    attron(COLOR_PAIR(2) | A_BOLD); //turns on yellow color and bold text
    mvprintw(ROWS+1, 2, "Score: %d", score); //prints score
    attroff(COLOR_PAIR(2) | A_BOLD); //turns off yellow color and bold text

    if (remaining > 0){ //if power up is active, display remaining time
        attron(COLOR_PAIR(2) | A_BOLD); //turns on yellow color and bold text
        mvprintw(ROWS + 1, 18, "POWER UP: %ds   ", remaining);    
        attroff(COLOR_PAIR(2) | A_BOLD); //turns off yellow color and bold text
    }

    else{
        mvprintw(ROWS + 1, 18, "                "); // clears text when power up expires
    }

}


void draw_border(WINDOW *win) { //draws a border around title/win/game windows
    wattron(win, COLOR_PAIR(1)); //turns on blue border
    box(win, 0, 0); //draws a box around the maze
    wattroff(win, COLOR_PAIR(1)); //turns off blue border
}

void title_screen(WINDOW *win) { //uses window instead of default screen 
    werase(win); //clears the window

    draw_border(win); //draws a border around the window

    wattron(win, COLOR_PAIR(2) | A_BOLD); 
    mvwprintw(win, 4, 8, " \U0001f63a PAC-CAT🐈 "); //prints title with emojis
    wattroff(win, COLOR_PAIR(2) | A_BOLD); 

    wattron(win, COLOR_PAIR(3) | A_BOLD); 

    mvwprintw(win, 7, 9, "WASD TO MOVE");
    mvwprintw(win, 8, 5, "HEARTS ARE POWER UPS");
    mvwprintw(win, 9, 2, "DON'T GET EATEN BY THE DOGS!");

    wattroff(win, COLOR_PAIR(3) | A_BOLD);

    wattron(win, COLOR_PAIR(2) | A_BOLD); 

    mvwprintw(win,13, 3, "..PRESS ANY KEY TO START..");
    mvwprintw(win, 1, 11, "X TO QUIT");
    wattroff(win, COLOR_PAIR(2) | A_BOLD);
    wrefresh(win); //refreshes the window to show the box

    wgetch(win); // waits for user input before starting the game

}

void win_screen(WINDOW *win, int score) {
    werase(win);
    draw_border(win);

    wattron(win, COLOR_PAIR(2) | A_BOLD);
    mvwprintw(win, 4, 8, "😺 YOU WIN! 🏆");
    mvwprintw(win, 7, 7, "FINAL SCORE: %d", score);
    mvwprintw(win, 11, 3, "..PRESS ANY KEY TO EXIT..");
    wattroff(win, COLOR_PAIR(2) | A_BOLD);
    wrefresh(win);

    wgetch(win); // waits for a key press 
}

void game_over_screen(WINDOW *win, int score) {
    werase(win);
    draw_border(win);

    wattron(win, COLOR_PAIR(3) | A_BOLD);
    mvwprintw(win, 4, 7, "😿 GAME OVER 💀");
    mvwprintw(win, 7, 7, "FINAL SCORE: %d", score);
    mvwprintw(win, 11, 3, "..PRESS ANY KEY TO EXIT..");
    wattroff(win, COLOR_PAIR(3) | A_BOLD);
    wrefresh(win);

    wgetch(win); // waits for key press
}

void eat_tile(int y, int x, int *score, time_t *power_end){
    if (maze[y][x] == L'.') {
        maze[y][x] = L' ';
        *score += 10;
    } else if (maze[y][x] == HEART) {
        maze[y][x] = L' ';
        *score += 100; //increases score by 100
        *power_end = time(NULL) + 10; //10 seconds of time to eat the cat
    }
}

int main(void) {
    setlocale(LC_ALL, "");
    srand(time(NULL));
    spawnpowerups();
    initscr();
    cbreak();
    noecho();
    curs_set(0);
    keypad(stdscr, TRUE);//allows keyboard input

    start_color(); 
    use_default_colors(); //Keeps terminals current background
    init_pair(1, COLOR_BLUE, -1); // blue for walls
    init_pair(2, COLOR_YELLOW, -1);  // yellow pellets
    init_pair(3, COLOR_RED, -1); // red for power ups

    WINDOW *win = newwin(15, 31, 1, 2); //creates a new window for the maze
    refresh(); //refreshes the screen to show the window
    title_screen(win); //displays title screen
    delwin(win);
    clear();

    int y = 1, x = 1, key;//initializes the position of the cat and the key variable
    const char *cat = "😺";

    const char *power_cat = "🐯"; // power up emoji 

    int score = 0;
    time_t power_end = 0;
    int was_powered = 0;
    int won = 0;
    int game_over = 0;

    maze[y][x] = L' '; // clears the dot under the cat's starting spot
    draw_maze(0);
    game_info(score, power_end);
    mvaddstr(y, x * 2, cat);
    refresh();

    timeout(100); // timer counts down 
    
//MOVEMENT ----------------------------------------------------------------------
     while ((key = getch()) != 'x' && key != 'X') {
        int powered = (time(NULL) < power_end);

    // If power-up expired,change maze back to normal
        if (powered != was_powered) {
            draw_maze(powered);
            was_powered = powered;
        }

        if (key != ERR) {
            int newy = y, newx = x;

            switch (key) {
                case 'w': newy--; break;
                case 's': newy++; break;
                case 'a': newx--; break;
                case 'd': newx++; break;
                default: break;
            }

            if ((newy != y || newx != x) && !is_wall(newy, newx)) {
                draw_tile(y, x, powered);
                y = newy;
                x = newx;

                eat_tile(y, x, &score, &power_end);

                if (!has_pellets_left()) {
                    won = 1;
                    break;
                }


                // rechecks in case heart was eaten
                powered = (time(NULL) < power_end);
                if (powered != was_powered) {
                    draw_maze(powered);
                    was_powered = powered;
                }
            }
        }

        game_info(score, power_end);

        if (powered) {
            mvaddstr(y, x * 2, power_cat);
        } else {
            mvaddstr(y, x * 2, cat);
        }

        refresh();
    }

    if (won || game_over) {
        clear();
        refresh();
        WINDOW *end_win = newwin(15, 31, 1, 2);
        if (won) {
            win_screen(end_win, score);
        } else {
            game_over_screen(end_win, score);
        }
        delwin(end_win);
    }

    endwin();
    return 0;
}