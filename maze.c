#include <locale.h>
#include <wchar.h>
#include <ncurses.h>
#include <time.h>
#include <stdlib.h>

#define HEIGHT 14
#define WIDTH 25
#define POWERPELLET 4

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
};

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
    while (spawn < POWERPELLET) {
        int x = rand() % HEIGHT;
        int y = rand() % WIDTH;
        if (maze[x][y] == L'.' && !(y == 1 && x == 1)) { //if the random position = pellet, replace with power up
            maze[x][y] = heart[spawn];
            spawn++;
        }
    }
}

void title_screen(void) {
    clear();

    attron(COLOR_PAIR(2) | A_BOLD); 
    mvprintw(4, 6, " \U0001f604 \U0001f604 PAC-CAT \U0001f604 \U0001f604");
    mvprintw(9, 4, "Press any key to start...");
    attroff(COLOR_PAIR(2) | A_BOLD);
    refresh();

    getch(); // waits for user input before starting the game
    clear(); 
}

int main(void) {
    setlocale(LC_ALL, ""); // needed for unicode emojis, walls and hearts 
    srand(time(NULL)); //random num generator to spawn power ups
    spawnpowerups(); //spawns power ups

    initscr();
    curs_set(0); //hides cursor

    start_color(); 
    use_default_colors();  //Keeps terminals current background
    init_pair(1, COLOR_BLUE, -1); // blue for walls
    init_pair(2, COLOR_YELLOW, -1);  // yellow pellets
    init_pair(3, COLOR_RED, -1); // red for power ups

    title_screen();

    //draws out maze
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (maze[i][j] == L'.') { //if its a pellet color it yellow
                attron(COLOR_PAIR(2));// pellets
                mvprintw(i, j, "%lc", maze[i][j]); //prints character
                attroff(COLOR_PAIR(2)); //turns off color pairs
            } else if (isheart(maze[i][j])) { //if its a power up color it red
                attron(COLOR_PAIR(3)); // power ups
                mvprintw(i, j, "%lc", maze[i][j]); //prints character
                attroff(COLOR_PAIR(3)); //turns off color pairs
            }
            else { //if its a wall color it blue
                attron(COLOR_PAIR(1)); // walls
                mvprintw(i, j, "%lc", maze[i][j]); //prints character
                attroff(COLOR_PAIR(1)); //turns off color pairs
            }
        }
    }

    mvprintw(1, 1, "\U0001f63a"); // prints the cat at the top left corner of the maze


    refresh();
    getch();
    endwin();

    return 0;
}
