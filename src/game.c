#include "game.h"

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "snake_utils.h"

/* Helper function definitions */
static void set_board_at(game_t *game, unsigned int row, unsigned int col, char ch);
static bool is_tail(char c);
static bool is_head(char c);
static bool is_snake(char c);
static char body_to_tail(char c);
static char head_to_body(char c);
static unsigned int get_next_row(unsigned int cur_row, char c);
static unsigned int get_next_col(unsigned int cur_col, char c);
static void find_head(game_t *game, unsigned int snum);
static char next_square(game_t *game, unsigned int snum);
static void update_tail(game_t *game, unsigned int snum);
static void update_head(game_t *game, unsigned int snum);

/* Task 1 */
game_t *create_default_game() {
  // Allocate memory for the game struct
  game_t *game = (game_t *)malloc(sizeof(game_t));
  if (game == NULL) {
    return NULL;
  }

  // Set up the game dimensions
  game->num_rows = 18;
  game->num_snakes = 1;

  // Allocate memory for the board (array of char pointers)
  game->board = (char **)malloc(game->num_rows * sizeof(char *));
  if (game->board == NULL) {
    free(game);
    return NULL;
  }

  // Allocate memory for each row and initialize the board
  for (unsigned int i = 0; i < game->num_rows; i++) {
    game->board[i] = (char *)malloc(22 * sizeof(char)); // 20 chars + '\n' + '\0'
    if (game->board[i] == NULL) {
      // Free previously allocated rows
      for (unsigned int j = 0; j < i; j++) {
        free(game->board[j]);
      }
      free(game->board);
      free(game);
      return NULL;
    }
  }

  // Initialize the board with the default layout
  strcpy(game->board[0],  "####################\n");
  strcpy(game->board[1],  "#                  #\n");
  strcpy(game->board[2],  "# d>D    *         #\n");
  strcpy(game->board[3],  "#                  #\n");
  strcpy(game->board[4],  "#                  #\n");
  strcpy(game->board[5],  "#                  #\n");
  strcpy(game->board[6],  "#                  #\n");
  strcpy(game->board[7],  "#                  #\n");
  strcpy(game->board[8],  "#                  #\n");
  strcpy(game->board[9],  "#                  #\n");
  strcpy(game->board[10], "#                  #\n");
  strcpy(game->board[11], "#                  #\n");
  strcpy(game->board[12], "#                  #\n");
  strcpy(game->board[13], "#                  #\n");
  strcpy(game->board[14], "#                  #\n");
  strcpy(game->board[15], "#                  #\n");
  strcpy(game->board[16], "#                  #\n");
  strcpy(game->board[17], "####################\n");

  // Allocate memory for the snake
  game->snakes = (snake_t *)malloc(sizeof(snake_t));
  if (game->snakes == NULL) {
    for (unsigned int i = 0; i < game->num_rows; i++) {
      free(game->board[i]);
    }
    free(game->board);
    free(game);
    return NULL;
  }

  // Initialize the snake
  game->snakes[0].tail_row = 2;
  game->snakes[0].tail_col = 2;
  game->snakes[0].head_row = 2;
  game->snakes[0].head_col = 4;
  game->snakes[0].live = true;

  return game;
}

/* Task 2 */
void free_game(game_t *game) {
  // Check if game is NULL
  if (game == NULL) {
    return;
  }

  // Free the board
  if (game->board != NULL) {
    // Free each row
    for (unsigned int i = 0; i < game->num_rows; i++) {
      if (game->board[i] != NULL) {
        free(game->board[i]);
      }
    }
    // Free the array of row pointers
    free(game->board);
  }

  // Free the snakes array
  if (game->snakes != NULL) {
    free(game->snakes);
  }

  // Free the game struct itself
  free(game);
}

/* Task 3 */
void print_board(game_t *game, FILE *fp) {
  // Check if game and fp are valid
  if (game == NULL || fp == NULL) {
    return;
  }

  // Print each row of the board
  for (unsigned int i = 0; i < game->num_rows; i++) {
    fprintf(fp, "%s", game->board[i]);
  }
}

/*
  Saves the current game into filename. Does not modify the game object.
  (already implemented for you).
*/
void save_board(game_t *game, char *filename) {
  FILE *f = fopen(filename, "w");
  print_board(game, f);
  fclose(f);
}

/* Task 4.1 */

/*
  Helper function to get a character from the board
  (already implemented for you).
*/
char get_board_at(game_t *game, unsigned int row, unsigned int col) { return game->board[row][col]; }

/*
  Helper function to set a character on the board
  (already implemented for you).
*/
static void set_board_at(game_t *game, unsigned int row, unsigned int col, char ch) {
  game->board[row][col] = ch;
}

/*
  Returns true if c is part of the snake's tail.
  The snake consists of these characters: "wasd"
  Returns false otherwise.
*/
static bool is_tail(char c) {
  return (c == 'w' || c == 'a' || c == 's' || c == 'd');
}

/*
  Returns true if c is part of the snake's head.
  The snake consists of these characters: "WASDx"
  Returns false otherwise.
*/
static bool is_head(char c) {
  return (c == 'W' || c == 'A' || c == 'S' || c == 'D' || c == 'x');
}

/*
  Returns true if c is part of the snake.
  The snake consists of these characters: "wasd^<v>WASDx"
*/
static bool is_snake(char c) {
  return (c == 'w' || c == 'a' || c == 's' || c == 'd' ||
          c == '^' || c == '<' || c == 'v' || c == '>' ||
          c == 'W' || c == 'A' || c == 'S' || c == 'D' || c == 'x');
}

/*
  Converts a character in the snake's body ("^<v>")
  to the matching character representing the snake's
  tail ("wasd").
*/
static char body_to_tail(char c) {
  switch (c) {
    case '^': return 'w';
    case '<': return 'a';
    case 'v': return 's';
    case '>': return 'd';
    default: return '?';
  }
}

/*
  Converts a character in the snake's head ("WASD")
  to the matching character representing the snake's
  body ("^<v>").
*/
static char head_to_body(char c) {
  switch (c) {
    case 'W': return '^';
    case 'A': return '<';
    case 'S': return 'v';
    case 'D': return '>';
    default: return '?';
  }
}

/*
  Returns cur_row + 1 if c is 'v' or 's' or 'S'.
  Returns cur_row - 1 if c is '^' or 'w' or 'W'.
  Returns cur_row otherwise.
*/
static unsigned int get_next_row(unsigned int cur_row, char c) {
  if (c == 'v' || c == 's' || c == 'S') {
    return cur_row + 1;
  } else if (c == '^' || c == 'w' || c == 'W') {
    return cur_row - 1;
  }
  return cur_row;
}

/*
  Returns cur_col + 1 if c is '>' or 'd' or 'D'.
  Returns cur_col - 1 if c is '<' or 'a' or 'A'.
  Returns cur_col otherwise.
*/
static unsigned int get_next_col(unsigned int cur_col, char c) {
  if (c == '>' || c == 'd' || c == 'D') {
    return cur_col + 1;
  } else if (c == '<' || c == 'a' || c == 'A') {
    return cur_col - 1;
  }
  return cur_col;
}

/*
  Task 4.2

  Helper function for update_game. Return the character in the cell the snake is moving into.

  This function should not modify anything.
*/
static char next_square(game_t *game, unsigned int snum) {
  // Get the current snake
  snake_t *snake = &(game->snakes[snum]);
  
  // Get the character at the head position
  char head_char = get_board_at(game, snake->head_row, snake->head_col);
  
  // Calculate the next position based on the head character
  unsigned int next_row = get_next_row(snake->head_row, head_char);
  unsigned int next_col = get_next_col(snake->head_col, head_char);
  
  // Return the character at the next position
  return get_board_at(game, next_row, next_col);
}

/*
  Task 4.3

  Helper function for update_game. Update the head...

  ...on the board: add a character where the snake is moving

  ...in the snake struct: update the row and col of the head

  Note that this function ignores food, walls, and snake bodies when moving the head.
*/
static void update_head(game_t *game, unsigned int snum) {
  // Get the current snake
  snake_t *snake = &(game->snakes[snum]);
  
  // Get the current head character
  char head_char = get_board_at(game, snake->head_row, snake->head_col);
  
  // Calculate the new head position
  unsigned int new_head_row = get_next_row(snake->head_row, head_char);
  unsigned int new_head_col = get_next_col(snake->head_col, head_char);
  
  // Convert the old head to a body character
  char body_char = head_to_body(head_char);
  set_board_at(game, snake->head_row, snake->head_col, body_char);
  
  // Place the new head at the new position
  set_board_at(game, new_head_row, new_head_col, head_char);
  
  // Update the snake struct with the new head position
  snake->head_row = new_head_row;
  snake->head_col = new_head_col;
}

/*
  Task 4.4

  Helper function for update_game. Update the tail...

  ...on the board: blank out the current tail, and change the new
  tail from a body character (^<v>) into a tail character (wasd)

  ...in the snake struct: update the row and col of the tail
*/
static void update_tail(game_t *game, unsigned int snum) {
  // Get the current snake
  snake_t *snake = &(game->snakes[snum]);
  
  // Get the current tail character
  char tail_char = get_board_at(game, snake->tail_row, snake->tail_col);
  
  // Calculate the new tail position (follow the direction of the tail)
  unsigned int new_tail_row = get_next_row(snake->tail_row, tail_char);
  unsigned int new_tail_col = get_next_col(snake->tail_col, tail_char);
  
  // Clear the old tail position
  set_board_at(game, snake->tail_row, snake->tail_col, ' ');
  
  // Get the character at the new tail position
  char new_tail_char = get_board_at(game, new_tail_row, new_tail_col);
  
  // Convert the body character to a tail character
  char tail = body_to_tail(new_tail_char);
  set_board_at(game, new_tail_row, new_tail_col, tail);
  
  // Update the snake struct with the new tail position
  snake->tail_row = new_tail_row;
  snake->tail_col = new_tail_col;
}

/* Task 4.5 */
void update_game(game_t *game, int (*add_food)(game_t *game)) {
  // Update each snake in the game
  for (unsigned int i = 0; i < game->num_snakes; i++) {
    // Skip dead snakes
    if (!game->snakes[i].live) {
      continue;
    }
    
    // Get what's in the next square
    char next = next_square(game, i);
    
    // Check for collision with wall or snake body
    if (next == '#' || is_snake(next)) {
      // Snake dies
      game->snakes[i].live = false;
      // Replace head with 'x'
      set_board_at(game, game->snakes[i].head_row, game->snakes[i].head_col, 'x');
      continue;
    }
    
    // Update the head
    update_head(game, i);
    
    // Check if the snake ate food
    if (next == '*') {
      // Snake grows (don't update tail)
      // Generate new food
      add_food(game);
    } else {
      // Normal movement - update tail
      update_tail(game, i);
    }
  }
}

/* Task 5.1 */
char *read_line(FILE *fp) {
  // Initial buffer size
  size_t buffer_size = 128;
  char *buffer = (char *)malloc(buffer_size);
  if (buffer == NULL) {
    return NULL;
  }
  
  // Read line using fgets
  if (fgets(buffer, (int)buffer_size, fp) == NULL) {
    // Either EOF or error
    free(buffer);
    return NULL;
  }
  
  // Check if we got the whole line
  size_t len = strlen(buffer);
  
  // If buffer was too small, keep reading
  while (len > 0 && buffer[len - 1] != '\n' && !feof(fp)) {
    // Resize buffer
    size_t new_size = buffer_size * 2;
    char *new_buffer = (char *)realloc(buffer, new_size);
    if (new_buffer == NULL) {
      free(buffer);
      return NULL;
    }
    buffer = new_buffer;
    
    // Read more
    if (fgets(buffer + len, (int)(new_size - len), fp) == NULL) {
      break;
    }
    
    buffer_size = new_size;
    len = strlen(buffer);
  }
  
  // Resize to exact size needed
  char *final_buffer = (char *)realloc(buffer, len + 1);
  if (final_buffer == NULL) {
    // If realloc fails, return original buffer
    return buffer;
  }
  
  return final_buffer;
}

/* Task 5.2 */
game_t *load_board(FILE *fp) {
  // Allocate memory for game struct
  game_t *game = (game_t *)malloc(sizeof(game_t));
  if (game == NULL) {
    return NULL;
  }
  
  // Initialize fields
  game->num_rows = 0;
  game->num_snakes = 0;
  game->snakes = NULL;
  game->board = NULL;
  
  // Count rows first to allocate the board array
  size_t capacity = 10;
  char **rows = (char **)malloc(capacity * sizeof(char *));
  if (rows == NULL) {
    free(game);
    return NULL;
  }
  
  // Read all lines
  char *line;
  while ((line = read_line(fp)) != NULL) {
    // Grow array if needed
    if (game->num_rows >= capacity) {
      capacity *= 2;
      char **new_rows = (char **)realloc(rows, capacity * sizeof(char *));
      if (new_rows == NULL) {
        // Free everything allocated so far
        for (unsigned int i = 0; i < game->num_rows; i++) {
          free(rows[i]);
        }
        free(rows);
        free(game);
        return NULL;
      }
      rows = new_rows;
    }
    
    rows[game->num_rows] = line;
    game->num_rows++;
  }
  
  // If no rows were read, clean up and return NULL
  if (game->num_rows == 0) {
    free(rows);
    free(game);
    return NULL;
  }
  
  // Resize to exact size needed
  game->board = (char **)realloc(rows, game->num_rows * sizeof(char *));
  if (game->board == NULL) {
    game->board = rows; // Use original if realloc fails
  }
  
  return game;
}

/*
  Task 6.1

  Helper function for initialize_snakes.
  Given a snake struct with the tail row and col filled in,
  trace through the board to find the head row and col, and
  fill in the head row and col in the struct.
*/
static void find_head(game_t *game, unsigned int snum) {
  // Get the snake we're working with
  snake_t *snake = &(game->snakes[snum]);
  
  // Start from the tail position
  unsigned int cur_row = snake->tail_row;
  unsigned int cur_col = snake->tail_col;
  
  // Get the character at the tail position
  char cur_char = get_board_at(game, cur_row, cur_col);
  
  // Trace through the snake until we find the head
  while (!is_head(cur_char)) {
    // Move to the next position based on the current character
    cur_row = get_next_row(cur_row, cur_char);
    cur_col = get_next_col(cur_col, cur_char);
    
    // Get the character at the new position
    cur_char = get_board_at(game, cur_row, cur_col);
  }
  
  // We found the head, update the snake struct
  snake->head_row = cur_row;
  snake->head_col = cur_col;
}

/* Task 6.2 */
game_t *initialize_snakes(game_t *game) {
  // First, count the number of snakes by looking for tail characters
  unsigned int snake_count = 0;
  for (unsigned int row = 0; row < game->num_rows; row++) {
    for (unsigned int col = 0; game->board[row][col] != '\0'; col++) {
      if (is_tail(game->board[row][col])) {
        snake_count++;
      }
    }
  }
  
  // Set the number of snakes
  game->num_snakes = snake_count;
  
  // If there are no snakes, just return
  if (snake_count == 0) {
    game->snakes = NULL;
    return game;
  }
  
  // Allocate memory for the snakes array
  game->snakes = (snake_t *)malloc(snake_count * sizeof(snake_t));
  if (game->snakes == NULL) {
    return NULL;
  }
  
  // Find each snake's tail and initialize the snake structs
  unsigned int snake_index = 0;
  for (unsigned int row = 0; row < game->num_rows; row++) {
    for (unsigned int col = 0; game->board[row][col] != '\0'; col++) {
      if (is_tail(game->board[row][col])) {
        // Initialize this snake
        game->snakes[snake_index].tail_row = row;
        game->snakes[snake_index].tail_col = col;
        game->snakes[snake_index].live = true;
        
        // Use find_head to find the head position
        find_head(game, snake_index);
        
        snake_index++;
      }
    }
  }
  
  return game;
}
