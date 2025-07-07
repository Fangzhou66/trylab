#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "asserts.h"
// Necessary due to static functions in game.c
#include "game.c"

/* Look at asserts.c for some helpful assert functions */

int greater_than_forty_two(int x) { return x > 42; }

bool is_vowel(char c) {
  char *vowels = "aeiouAEIOU";
  for (int i = 0; i < strlen(vowels); i++) {
    if (c == vowels[i]) {
      return true;
    }
  }
  return false;
}

/*
  Example 1: Returns true if all test cases pass. False otherwise.
    The function greater_than_forty_two(int x) will return true if x > 42. False otherwise.
    Note: This test is NOT comprehensive
*/
bool test_greater_than_forty_two() {
  int testcase_1 = 42;
  bool output_1 = greater_than_forty_two(testcase_1);
  if (!assert_false("output_1", output_1)) {
    return false;
  }

  int testcase_2 = -42;
  bool output_2 = greater_than_forty_two(testcase_2);
  if (!assert_false("output_2", output_2)) {
    return false;
  }

  int testcase_3 = 4242;
  bool output_3 = greater_than_forty_two(testcase_3);
  if (!assert_true("output_3", output_3)) {
    return false;
  }

  return true;
}

/*
  Example 2: Returns true if all test cases pass. False otherwise.
    The function is_vowel(char c) will return true if c is a vowel (i.e. c is a,e,i,o,u)
    and returns false otherwise
    Note: This test is NOT comprehensive
*/
bool test_is_vowel() {
  char testcase_1 = 'a';
  bool output_1 = is_vowel(testcase_1);
  if (!assert_true("output_1", output_1)) {
    return false;
  }

  char testcase_2 = 'e';
  bool output_2 = is_vowel(testcase_2);
  if (!assert_true("output_2", output_2)) {
    return false;
  }

  char testcase_3 = 'i';
  bool output_3 = is_vowel(testcase_3);
  if (!assert_true("output_3", output_3)) {
    return false;
  }

  char testcase_4 = 'o';
  bool output_4 = is_vowel(testcase_4);
  if (!assert_true("output_4", output_4)) {
    return false;
  }

  char testcase_5 = 'u';
  bool output_5 = is_vowel(testcase_5);
  if (!assert_true("output_5", output_5)) {
    return false;
  }

  char testcase_6 = 'k';
  bool output_6 = is_vowel(testcase_6);
  if (!assert_false("output_6", output_6)) {
    return false;
  }

  return true;
}

/* Task 4.1 */

bool test_is_tail() {
  // Test valid tail characters
  if (!assert_true("is_tail('w')", is_tail('w'))) return false;
  if (!assert_true("is_tail('a')", is_tail('a'))) return false;
  if (!assert_true("is_tail('s')", is_tail('s'))) return false;
  if (!assert_true("is_tail('d')", is_tail('d'))) return false;
  
  // Test invalid tail characters
  if (!assert_false("is_tail('W')", is_tail('W'))) return false;
  if (!assert_false("is_tail('A')", is_tail('A'))) return false;
  if (!assert_false("is_tail('S')", is_tail('S'))) return false;
  if (!assert_false("is_tail('D')", is_tail('D'))) return false;
  if (!assert_false("is_tail('^')", is_tail('^'))) return false;
  if (!assert_false("is_tail('<')", is_tail('<'))) return false;
  if (!assert_false("is_tail('v')", is_tail('v'))) return false;
  if (!assert_false("is_tail('>')", is_tail('>'))) return false;
  if (!assert_false("is_tail('x')", is_tail('x'))) return false;
  if (!assert_false("is_tail('#')", is_tail('#'))) return false;
  if (!assert_false("is_tail('*')", is_tail('*'))) return false;
  if (!assert_false("is_tail(' ')", is_tail(' '))) return false;
  
  return true;
}

bool test_is_head() {
  // Test valid head characters
  if (!assert_true("is_head('W')", is_head('W'))) return false;
  if (!assert_true("is_head('A')", is_head('A'))) return false;
  if (!assert_true("is_head('S')", is_head('S'))) return false;
  if (!assert_true("is_head('D')", is_head('D'))) return false;
  if (!assert_true("is_head('x')", is_head('x'))) return false;
  
  // Test invalid head characters
  if (!assert_false("is_head('w')", is_head('w'))) return false;
  if (!assert_false("is_head('a')", is_head('a'))) return false;
  if (!assert_false("is_head('s')", is_head('s'))) return false;
  if (!assert_false("is_head('d')", is_head('d'))) return false;
  if (!assert_false("is_head('^')", is_head('^'))) return false;
  if (!assert_false("is_head('<')", is_head('<'))) return false;
  if (!assert_false("is_head('v')", is_head('v'))) return false;
  if (!assert_false("is_head('>')", is_head('>'))) return false;
  if (!assert_false("is_head('#')", is_head('#'))) return false;
  if (!assert_false("is_head('*')", is_head('*'))) return false;
  if (!assert_false("is_head(' ')", is_head(' '))) return false;
  
  return true;
}

bool test_is_snake() {
  // Test all valid snake characters
  // Tail characters
  if (!assert_true("is_snake('w')", is_snake('w'))) return false;
  if (!assert_true("is_snake('a')", is_snake('a'))) return false;
  if (!assert_true("is_snake('s')", is_snake('s'))) return false;
  if (!assert_true("is_snake('d')", is_snake('d'))) return false;
  
  // Body characters
  if (!assert_true("is_snake('^')", is_snake('^'))) return false;
  if (!assert_true("is_snake('<')", is_snake('<'))) return false;
  if (!assert_true("is_snake('v')", is_snake('v'))) return false;
  if (!assert_true("is_snake('>')", is_snake('>'))) return false;
  
  // Head characters
  if (!assert_true("is_snake('W')", is_snake('W'))) return false;
  if (!assert_true("is_snake('A')", is_snake('A'))) return false;
  if (!assert_true("is_snake('S')", is_snake('S'))) return false;
  if (!assert_true("is_snake('D')", is_snake('D'))) return false;
  if (!assert_true("is_snake('x')", is_snake('x'))) return false;
  
  // Test invalid characters
  if (!assert_false("is_snake('#')", is_snake('#'))) return false;
  if (!assert_false("is_snake('*')", is_snake('*'))) return false;
  if (!assert_false("is_snake(' ')", is_snake(' '))) return false;
  if (!assert_false("is_snake('e')", is_snake('e'))) return false;
  if (!assert_false("is_snake('Z')", is_snake('Z'))) return false;
  
  return true;
}

bool test_body_to_tail() {
  // Test valid conversions
  if (!assert_equals_char("body_to_tail('^')", 'w', body_to_tail('^'))) return false;
  if (!assert_equals_char("body_to_tail('<')", 'a', body_to_tail('<'))) return false;
  if (!assert_equals_char("body_to_tail('v')", 's', body_to_tail('v'))) return false;
  if (!assert_equals_char("body_to_tail('>')", 'd', body_to_tail('>'))) return false;
  
  // Test undefined behavior (should return '?')
  if (!assert_equals_char("body_to_tail('W')", '?', body_to_tail('W'))) return false;
  if (!assert_equals_char("body_to_tail('a')", '?', body_to_tail('a'))) return false;
  if (!assert_equals_char("body_to_tail('#')", '?', body_to_tail('#'))) return false;
  
  return true;
}

bool test_head_to_body() {
  // Test valid conversions
  if (!assert_equals_char("head_to_body('W')", '^', head_to_body('W'))) return false;
  if (!assert_equals_char("head_to_body('A')", '<', head_to_body('A'))) return false;
  if (!assert_equals_char("head_to_body('S')", 'v', head_to_body('S'))) return false;
  if (!assert_equals_char("head_to_body('D')", '>', head_to_body('D'))) return false;
  
  // Test undefined behavior (should return '?')
  if (!assert_equals_char("head_to_body('w')", '?', head_to_body('w'))) return false;
  if (!assert_equals_char("head_to_body('^')", '?', head_to_body('^'))) return false;
  if (!assert_equals_char("head_to_body('x')", '?', head_to_body('x'))) return false;
  if (!assert_equals_char("head_to_body('#')", '?', head_to_body('#'))) return false;
  
  return true;
}

bool test_get_next_row() {
  // Test downward movement
  if (!assert_equals_unsigned_int("get_next_row(5, 'v')", 6, get_next_row(5, 'v'))) return false;
  if (!assert_equals_unsigned_int("get_next_row(5, 's')", 6, get_next_row(5, 's'))) return false;
  if (!assert_equals_unsigned_int("get_next_row(5, 'S')", 6, get_next_row(5, 'S'))) return false;
  
  // Test upward movement
  if (!assert_equals_unsigned_int("get_next_row(5, '^')", 4, get_next_row(5, '^'))) return false;
  if (!assert_equals_unsigned_int("get_next_row(5, 'w')", 4, get_next_row(5, 'w'))) return false;
  if (!assert_equals_unsigned_int("get_next_row(5, 'W')", 4, get_next_row(5, 'W'))) return false;
  
  // Test no vertical movement
  if (!assert_equals_unsigned_int("get_next_row(5, '>')", 5, get_next_row(5, '>'))) return false;
  if (!assert_equals_unsigned_int("get_next_row(5, '<')", 5, get_next_row(5, '<'))) return false;
  if (!assert_equals_unsigned_int("get_next_row(5, 'd')", 5, get_next_row(5, 'd'))) return false;
  if (!assert_equals_unsigned_int("get_next_row(5, 'D')", 5, get_next_row(5, 'D'))) return false;
  if (!assert_equals_unsigned_int("get_next_row(5, 'a')", 5, get_next_row(5, 'a'))) return false;
  if (!assert_equals_unsigned_int("get_next_row(5, 'A')", 5, get_next_row(5, 'A'))) return false;
  if (!assert_equals_unsigned_int("get_next_row(5, '#')", 5, get_next_row(5, '#'))) return false;
  
  // Test edge cases
  if (!assert_equals_unsigned_int("get_next_row(0, 'v')", 1, get_next_row(0, 'v'))) return false;
  if (!assert_equals_unsigned_int("get_next_row(1, '^')", 0, get_next_row(1, '^'))) return false;
  
  return true;
}

bool test_get_next_col() {
  // Test rightward movement
  if (!assert_equals_unsigned_int("get_next_col(5, '>')", 6, get_next_col(5, '>'))) return false;
  if (!assert_equals_unsigned_int("get_next_col(5, 'd')", 6, get_next_col(5, 'd'))) return false;
  if (!assert_equals_unsigned_int("get_next_col(5, 'D')", 6, get_next_col(5, 'D'))) return false;
  
  // Test leftward movement
  if (!assert_equals_unsigned_int("get_next_col(5, '<')", 4, get_next_col(5, '<'))) return false;
  if (!assert_equals_unsigned_int("get_next_col(5, 'a')", 4, get_next_col(5, 'a'))) return false;
  if (!assert_equals_unsigned_int("get_next_col(5, 'A')", 4, get_next_col(5, 'A'))) return false;
  
  // Test no horizontal movement
  if (!assert_equals_unsigned_int("get_next_col(5, '^')", 5, get_next_col(5, '^'))) return false;
  if (!assert_equals_unsigned_int("get_next_col(5, 'v')", 5, get_next_col(5, 'v'))) return false;
  if (!assert_equals_unsigned_int("get_next_col(5, 'w')", 5, get_next_col(5, 'w'))) return false;
  if (!assert_equals_unsigned_int("get_next_col(5, 'W')", 5, get_next_col(5, 'W'))) return false;
  if (!assert_equals_unsigned_int("get_next_col(5, 's')", 5, get_next_col(5, 's'))) return false;
  if (!assert_equals_unsigned_int("get_next_col(5, 'S')", 5, get_next_col(5, 'S'))) return false;
  if (!assert_equals_unsigned_int("get_next_col(5, '#')", 5, get_next_col(5, '#'))) return false;
  
  // Test edge cases
  if (!assert_equals_unsigned_int("get_next_col(0, '>')", 1, get_next_col(0, '>'))) return false;
  if (!assert_equals_unsigned_int("get_next_col(1, '<')", 0, get_next_col(1, '<'))) return false;
  
  return true;
}

bool test_customs() {
  if (!test_greater_than_forty_two()) {
    printf("%s\n", "test_greater_than_forty_two failed.");
    return false;
  }
  if (!test_is_vowel()) {
    printf("%s\n", "test_is_vowel failed.");
    return false;
  }
  if (!test_is_tail()) {
    printf("%s\n", "test_is_tail failed");
    return false;
  }
  if (!test_is_head()) {
    printf("%s\n", "test_is_head failed");
    return false;
  }
  if (!test_is_snake()) {
    printf("%s\n", "test_is_snake failed");
    return false;
  }
  if (!test_body_to_tail()) {
    printf("%s\n", "test_body_to_tail failed");
    return false;
  }
  if (!test_head_to_body()) {
    printf("%s\n", "test_head_to_body failed");
    return false;
  }
  if (!test_get_next_row()) {
    printf("%s\n", "test_get_next_row failed");
    return false;
  }
  if (!test_get_next_col()) {
    printf("%s\n", "test_get_next_col failed");
    return false;
  }
  return true;
}

int main(int argc, char *argv[]) {
  init_colors();

  if (!test_and_print("custom", test_customs)) {
    return 0;
  }

  return 0;
}
