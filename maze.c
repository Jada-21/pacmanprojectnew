#include <locale.h>
#include <wchar.h>
#include <ncurses.h>
#include <time.h>
#include <stdlib.h>

#define HEIGHT 14
#define WIDTH 25
#define POWERPELLET 4

//compile and run: gcc maze.c -o maze -lncursesw && ./maze

//1 index wide maze with walls and pellets
wchar_t maze[HEIGHT][WIDTH + 1] = {
    L"┌───────────┬───────────┐",
    L"│...........│...........│",
    L"│.┌───┐.┌─┐.│.┌─┐.┌───┐.│",
    L"│.└───┘.└─┘.│.└─┘.└───┘.│",
    L"│.......................│",
    L"│.┌┐....┌──   ──┐....┌┐.│",
    L"│.││....│       │....││.│",
    L"│.││....│       │....││.│",
    L"│.└┘....└───────┘....└┘.│",
    L"│.......................│",
    L"│.┌───┐.┌───────┐.┌───┐.│",
    L"│.└───┘.└───┬───┘.└───┘.│",
    L"│...........│...........│",
    L"└───────────┴───────────┘"
}; //L stands for wide char

//heart power ups
wchar_t heart[POWERPELLET] = {
    L'♥',
    L'♥',
    L'♥',
    L'♥'
};

int isheart(wchar_t c) { //checks if heart emoji
    for (int i = 0; i < POWERPELLET; i++) {
        if (c == heart[i]) {
            return 1;
        }
    }
    return 0;
}

void spawnpowerups(void) { //spawns heart power ups 
    int spawn = 0;
    while (spawn < POWERPELLET) { //while there are still power ups to spawn
        int x = rand() % HEIGHT; //random x position in the maze
        int y = rand() % WIDTH;  //random y position in the maze
        if (maze[x][y] == L'.' && !(y == 1 && x == 1)) { //if the random position = pellet, replace with power up
            maze[x][y] = heart[spawn];
            spawn++;
        }
    }
}

void draw_border(WINDOW *win) { //draws a border around the maze
    wattron(win, COLOR_PAIR(1)); //turns on blue border
    box(win, 0, 0); //draws a box around the maze
    wattroff(win, COLOR_PAIR(1)); //turns off blue border
}

void game_info(WINDOW *win, int score) { //displays game info at the top of the maze
    wattron(win, COLOR_PAIR(2) | A_BOLD); //turns on yellow color and bold text
    mvwprintw(win, 1, 3, "Score: %d", score); //prints score
    wattroff(win, COLOR_PAIR(2) | A_BOLD); //turns off yellow color and bold text
}

void title_screen(WINDOW *win) { //uses window instead of default screen 
    werase(win); //clears the window

    draw_border(win); //draws a border around the window

    wattron(win, COLOR_PAIR(2) | A_BOLD); 
    mvwprintw(win, 4, 8, " \U0001f63a PAC-CAT🐈 "); //prints title with emojis
    mvwprintw(win, 11, 3, "Press any key to start...");
    wattroff(win, COLOR_PAIR(2) | A_BOLD);
    wrefresh(win); //refreshes the window to show the box

    wgetch(win); // waits for user input before starting the game

}

void draw_maze(WINDOW *win, int offset_x, int offset_y) { //draws the maze in the window
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (maze[i][j] == L'.') { //if its a pellet color it yellow
                wattron(win, COLOR_PAIR(2));// pellets
                mvwprintw(win, i + offset_y, j + offset_x, "%lc", maze[i][j]); //prints character
                wattroff(win, COLOR_PAIR(2)); //turns off color pairs
            } else if (isheart(maze[i][j])) { //if its a power up color it red
                wattron(win, COLOR_PAIR(3)); // power ups
                mvwprintw(win, i + offset_y, j + offset_x, "%lc", maze[i][j]); //prints character
                wattroff(win, COLOR_PAIR(3)); //turns off color pairs
            }
            else { //if its a wall color it blue
                wattron(win, COLOR_PAIR(1)); // walls
                mvwprintw(win, i + offset_y, j + offset_x, "%lc", maze[i][j]); //prints character
                wattroff(win, COLOR_PAIR(1)); //turns off color pairs
            }
        }
    }
}
int main(void) {
    setlocale(LC_ALL, ""); // needed for unicode emojis, walls and hearts 
    srand(time(NULL)); //random num generator to spawn power ups
    spawnpowerups(); //spawns power ups

    initscr();
    noecho(); //prevents user input from being printed to the screen
    curs_set(0); //hides cursor

    start_color(); 
    use_default_colors(); //Keeps terminals current background
    init_pair(1, COLOR_BLUE, -1); // blue for walls
    init_pair(2, COLOR_YELLOW, -1);  // yellow pellets
    init_pair(3, COLOR_RED, -1); // red for power ups

    WINDOW *win = newwin(20, 31, 1, 2); //creates a new window for the maze
    refresh(); //refreshes the screen to show the window
    title_screen(win); //displays title screen

    werase(win); //clears the window
    draw_border(win); //draws a border around the maze

    int score = 0; //initial score

    game_info(win, score); //displays game info

    int offset_x = 3; //offset for the maze to be centered in the window
    int offset_y = 3; //offset for the maze to be centered in the window

    draw_maze(win, offset_x, offset_y); //draws the maze

    mvwprintw(win, 1 + offset_y, 1 + offset_x, "\U0001f63a"); // prints the cat at the top left corner of the maze

    wrefresh(win); 
    wgetch(win); //waits for user input before exiting
    delwin(win); //deletes the window
    endwin(); //ends ncurses mode

    return 0;
}


