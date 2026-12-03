#define _XOPEN_SOURCE_EXTENDED 1 //this allows wide character support
#include <wchar.h>// wide character handler
#include <locale.h>//needed for  emojis!
#include <ncurses.h>
#include <time.h>
#include <stdlib.h>

#define ROWS 32
#define COLS 27
#define POWERPELLET 4 //number of power ups to spawn
#define HEART L'♥' //heart symbol for power up
#define NUM_DOGS 4
#define DOG_SPEED 4 // moves every 4 ticks (400ms with timeout(100))


//gcc final.c -lncursesw -o execute && ./execute      <<<---- to run

wchar_t maze[ROWS][COLS + 1] = {
    L"┌───────────┬───────────┐",
    L"│...........│...........│",
    L"│.┌───┐.┌─┐.│.┌─┐.┌───┐.│",
    L"│.└───┘.└─┘.│.└─┘.└───┘.│",
    L"│.......................│",
    L"│.┌───┐.┌──┐.┌──┐.┌───┐.│",
    L"│.│   │.│  │.│  │.│   │.│",
    L"│.│   │.│  │.│  │.│   │.│",
    L"│.└───┘.└──┘.└──┘.└───┘.│",
    L"│.......................│",
    L"│.┌───┐.┌───────┐.┌───┐.│",
    L"│.└───┘.└───────┘.└───┘.│",
    L"│.......................│",
    L"└───────┐.┌───┐.┌───────┘",
    L"┌─┐   ┌─┘.└───┘.└─┐   ┌─┐",
    L"│.│   │.....│.....│   │.│",
    L"│.└───┘.┌───┴───┐.└───┘.│",
    L"│.......│       │.......│",
    L"│.─────.└───────┘.─────.│",
    L"│.......................│",
    L"└───────┐.┌───┐.┌───────┘",
    L"┌───────┘.└───┘.└───────┐",
    L"│.......................│",
    L"│.┌───┐.┌─┐.│.┌─┐.┌───┐.│",
    L"│.└───┘.└─┘.│.└─┘.└───┘.│",
    L"│.......................│",
    L"│.┌───┐.┌───────┐.┌───┐.│",
    L"│.│   │.│       │.│   │.│",
    L"│.│   │.│       │.│   │.│",
    L"│.└───┘.└───────┘.└───┘.│",
    L"│.......................│",
    L"└───────────────────────┘"
};


//Wall Protection------------------------------------------------------------------
int is_wall(int y, int x) {\
    //function to handle collision with walls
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
//Dog Movement Logic-------------------------------------------------------------------------
void dog_step(int *gy, int *gx, int cat_y, int cat_x) {
    //step one tile toward the cat's coordinates, never into a wall 
    int sx = (cat_x > *gx) - (cat_x < *gx);  //-1, 0, or 1
    int sy = (cat_y > *gy) - (cat_y < *gy);

    if (sx != 0 && !is_wall(*gy, *gx + sx))
        *gx += sx;//try horizontal first 
    else if (sy != 0 && !is_wall(*gy + sy, *gx))
        *gy += sy; //vertical 
}
//Respawn Dogs-------------------------------------------------------------------------------------
void respawn_dog(int *gy, int *gx, int cat_y, int cat_x) {
    while (1) {
        int ry = rand() % ROWS;
        int rx = rand() % COLS;

        //only respawns on pellet tiles and up to 6 tiles away from the cat, so it doesn't spawn right on top of you
        if ((maze[ry][rx] == L'.') && abs(ry - cat_y) + abs(rx - cat_x) >= 6) {
            *gy = ry;
            *gx = rx;
            break;
        }
    }
}
//Spawn in Dog Ghosts---------------------------------------------------------------------
void spawn_dogs(int gy[], int gx[]) {
    for (int i = 0; i < NUM_DOGS; i++) {
        respawn_dog(&gy[i], &gx[i], 1, 1);
    }
}

//Check Pellets----------------------------------------------------------------------
int has_pellets_left(void) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (maze[i][j] == L'.' || maze[i][j] == HEART) {
                return 1; //still pellets / hearts left
            }
        }
    }
    return 0; //all eaten 
}


//Fillers for the maze-----------------------------------------------------------------------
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
    if (powered) 
        color = 3; //colors pellets red for whole aaze 
    else {
        if (c == L'.') color = 2; // yellow pellets
        else if (c == HEART) color = 3; // red hearts
    }

    attron(COLOR_PAIR(color));
    mvprintw(y, x * 2, "%lc%lc", c, f);//pellets get spaced out and there is the same ammount of space and the gaps are filled
    //filler is used to double space the map for better readility
    attroff(COLOR_PAIR(color));

}
//Draws the Maze-------------------------------------------------------------------------------------
void draw_maze(int powered) { //draws the maze and colors the pellets red when powered up
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            draw_tile(i, j, powered); 
        }
    }
}
//PowerUps!-----------------------------------------------------------------------------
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
//Game Info---------------------------------------------------------------------------------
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

//Border for Game----------------------------------------------------------------------------
void draw_border(WINDOW *win) { //draws a border around title/win/game windows
    wattron(win, COLOR_PAIR(1)); //turns on blue border
    box(win, 0, 0); //draws a box around the maze
    wattroff(win, COLOR_PAIR(1)); //turns off blue border
}
//Opening Screen--------------------------------------------------------------------------------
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
//Win Screen----------------------------------------------------------------------------------
void win_screen(WINDOW *win, int score) {
    werase(win);
    draw_border(win);

    wattron(win, COLOR_PAIR(2) | A_BOLD);
    mvwprintw(win, 4, 8, "😺 YOU WIN! 🏆");
    mvwprintw(win, 7, 7, "FINAL SCORE: %d", score);
    mvwprintw(win, 11, 3, "..PRESS ANY KEY TO EXIT..");
    wattroff(win, COLOR_PAIR(2) | A_BOLD);
    wrefresh(win);

    napms(300); // brief pause so the screen shows
    flushinp(); // clears any held movement keys

    wgetch(win); // waits for a key press 
}
//Lose Screen--------------------------------------------------------------------------
void game_over_screen(WINDOW *win, int score) {
    werase(win);
    draw_border(win);

    wattron(win, COLOR_PAIR(3) | A_BOLD);
    mvwprintw(win, 4, 7, "😿 GAME OVER 💀");
    mvwprintw(win, 7, 7, "FINAL SCORE: %d", score);
    mvwprintw(win, 11, 3, "..PRESS ANY KEY TO EXIT..");
    wattroff(win, COLOR_PAIR(3) | A_BOLD);
    wrefresh(win);

    napms(300); // brief pause so the screen shows
    flushinp(); // clears any held movement keys

    wgetch(win); // waits for key press
}
//Eat Pellets and Hearts----------------------------------------------------------------------------------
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




//MAIN-------------------------------------------------------------------------------------------------------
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

    const char *dog = "🐶";

    int gy[NUM_DOGS], gx[NUM_DOGS];
    int turn = 0;
    spawn_dogs(gy, gx);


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
    
//Movement for Cat ----------------------------------------------------------------------
     while ((key = getch()) != 'x' && key != 'X') {
        int powered = (time(NULL) < power_end);

        // If power-up expired,change maze back to normal
        if (powered != was_powered) {
            draw_maze(powered);
            was_powered = powered;
        }

        //key controls for cat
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
                    break;//breaks out of the loop once all pellets are gone
                }


                //rechecks in case heart was eaten
                powered = (time(NULL) < power_end);
                if (powered != was_powered) {
                    draw_maze(powered);
                    was_powered = powered;
                }
            }
        }

        //check collision in case the cat walked into a dog
        for (int i = 0; i < NUM_DOGS; i++) {
            if (gy[i] == y && gx[i] == x) {
                if (powered) {
                    score += 200;
                    respawn_dog(&gy[i], &gx[i], y, x);
                } else {
                    game_over = 1;
                    break;
                }
            }
        }
        if (game_over) break;
//Movement for Dogs---------------------------------------------------------------------
        turn++;
        if (turn % DOG_SPEED == 0) {//moves dog at dog speed
            for (int i = 0; i < NUM_DOGS; i++) {//for each dog
                draw_tile(gy[i], gx[i], powered);//redraw the pellets and hearts under the dog of the tiles they go over

                int ny = gy[i];
                int nx = gx[i];
                dog_step(&ny, &nx, y, x);//copy of dogs coords get sent to check if there is a wall

                int blocked = 0;
                for (int j = 0; j < NUM_DOGS; j++) {
                    if (j != i && gy[j] == ny && gx[j] == nx) //if there is a dog already on the tile that the dog wants to go, it is blocked
                        blocked = 1;
                }

                if (!blocked) {//if it isn't blocked, then move the puppy
                    gy[i] = ny;
                    gx[i] = nx;
                }
            }
        }

        if (game_over) 
            break;

    //draw 4 dogs-----------------------------------------
        for (int i = 0; i < NUM_DOGS; i++) {
            mvaddstr(gy[i], gx[i] * 2, dog);
        }
        game_info(score, power_end);

        if (powered) {//cat eats dog when powered
            mvaddstr(y, x * 2, power_cat);
        } else {
            mvaddstr(y, x * 2, cat);
        }

        refresh();
    }
    //Game Over screen -------------------------------------------------
    if (won || game_over) {
        clear();
        refresh();
        WINDOW *end_win = newwin(15, 31, 1, 2);
        if (won) {//win screen
            win_screen(end_win, score);
        } else {//Lose screen
            game_over_screen(end_win, score);
        }
        delwin(end_win);
    }

    endwin();
    return 0;
}