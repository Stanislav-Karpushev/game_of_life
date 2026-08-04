#include <ncurses.h>
#include <stdio.h>

#define WIDTH 80
#define HEIGHT 25
#define MIN_DELAY 20000
#define MAX_DELAY 300000
#define DELAY_STEP 20000

void clear_grid(int grid[HEIGHT][WIDTH]);
void read_initial_state(int grid[HEIGHT][WIDTH]);
void init_screen(void);
void run_game_loop(int current[HEIGHT][WIDTH], int next[HEIGHT][WIDTH]);
void draw_grid(int grid[HEIGHT][WIDTH], int delay);
int adjust_delay(int key, int delay);
void next_generation(int current[HEIGHT][WIDTH], int next[HEIGHT][WIDTH]);
int count_neighbors(int grid[HEIGHT][WIDTH], int row, int col);
int get_cell(int grid[HEIGHT][WIDTH], int row, int col);
void copy_grid(int dest[HEIGHT][WIDTH], int src[HEIGHT][WIDTH]);

int main() {
  int current[HEIGHT][WIDTH];
  int next[HEIGHT][WIDTH];

  read_initial_state(current);
  clear_grid(next);

  init_screen();
  run_game_loop(current, next);
  endwin();

  return 0;
}

void clear_grid(int grid[HEIGHT][WIDTH]) {
  for (int row = 0; row < HEIGHT; row++) {
    for (int col = 0; col < WIDTH; col++) {
      grid[row][col] = 0;
    }
  }
}

void read_initial_state(int grid[HEIGHT][WIDTH]) {
  char line[WIDTH + 2];
  clear_grid(grid);

  for (int row = 0; row < HEIGHT; row++) {
    if (fgets(line, sizeof(line), stdin) == NULL)
      break;

    for (int col = 0; col < WIDTH && line[col] != '\0' && line[col] != '\n';
         col++) {
      grid[row][col] = (line[col] == '1' || line[col] == '*') ? 1 : 0;
    }
  }
}

void init_screen(void) {
  FILE *terminal = freopen("/dev/tty", "r", stdin);
  newterm(NULL, stdout, terminal);
  noecho();
  curs_set(0);
  nodelay(stdscr, TRUE);
  keypad(stdscr, TRUE);
}

void run_game_loop(int current[HEIGHT][WIDTH], int next[HEIGHT][WIDTH]) {
  int delay = MAX_DELAY / 2;
  int running = 1;

  while (running) {
    draw_grid(current, delay);

    int key = getch();
    if (key == ' ') {
      running = 0;
    } else {
      delay = adjust_delay(key, delay);
    }
    next_generation(current, next);
    copy_grid(current, next);
    napms(delay / 1000);
  }
}

void draw_grid(int grid[HEIGHT][WIDTH], int delay) {
  clear();
  for (int row = 0; row < HEIGHT; row++) {
    for (int col = 0; col < WIDTH; col++) {
      mvaddch(row, col, grid[row][col] ? '*' : '.');
    }
  }
  mvprintw(HEIGHT, 0,
           "Speed delay: %d us. A - faster, Z - slower, SPACE - quit", delay);
  refresh();
}

int adjust_delay(int key, int delay) {
  if (key == 'a' || key == 'A') {
    delay -= DELAY_STEP;
    if (delay < MIN_DELAY)
      delay = MIN_DELAY;
  }
  if (key == 'z' || key == 'Z') {
    delay += DELAY_STEP;
    if (delay > MAX_DELAY)
      delay = MAX_DELAY;
  }
  return delay;
}

void next_generation(int current[HEIGHT][WIDTH], int next[HEIGHT][WIDTH]) {
  for (int row = 0; row < HEIGHT; row++) {
    for (int col = 0; col < WIDTH; col++) {
      int neighbors = count_neighbors(current, row, col);
      if (current[row][col] == 1)
        next[row][col] = (neighbors == 2 || neighbors == 3) ? 1 : 0;
      else
        next[row][col] = (neighbors == 3) ? 1 : 0;
    }
  }
}

int count_neighbors(int grid[HEIGHT][WIDTH], int row, int col) {
  int count = 0;
  count += get_cell(grid, row - 1, col - 1);
  count += get_cell(grid, row - 1, col);
  count += get_cell(grid, row - 1, col + 1);
  count += get_cell(grid, row, col - 1);
  count += get_cell(grid, row, col + 1);
  count += get_cell(grid, row + 1, col - 1);
  count += get_cell(grid, row + 1, col);
  count += get_cell(grid, row + 1, col + 1);
  return count;
}

int get_cell(int grid[HEIGHT][WIDTH], int row, int col) {
  if (row < 0)
    row = HEIGHT - 1;
  if (row >= HEIGHT)
    row = 0;
  if (col < 0)
    col = WIDTH - 1;
  if (col >= WIDTH)
    col = 0;
  return grid[row][col];
}

void copy_grid(int dest[HEIGHT][WIDTH], int src[HEIGHT][WIDTH]) {
  for (int row = 0; row < HEIGHT; row++) {
    for (int col = 0; col < WIDTH; col++) {
      dest[row][col] = src[row][col];
    }
  }
}