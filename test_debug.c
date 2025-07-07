#include <stdio.h>
#include "src/game.c"

int main() {
    game_t *game = create_default_game();
    printf("Snake head position: row=%u, col=%u\n", game->snakes[0].head_row, game->snakes[0].head_col);
    char head_char = get_board_at(game, game->snakes[0].head_row, game->snakes[0].head_col);
    printf("Head character: '%c'\n", head_char);
    unsigned int next_row = get_next_row(game->snakes[0].head_row, head_char);
    unsigned int next_col = get_next_col(game->snakes[0].head_col, head_char);
    printf("Next position: row=%u, col=%u\n", next_row, next_col);
    char next_char = get_board_at(game, next_row, next_col);
    printf("Next character: '%c'\n", next_char);
    char result = next_square(game, 0);
    printf("next_square result: '%c'\n", result);
    free_game(game);
    return 0;
}
