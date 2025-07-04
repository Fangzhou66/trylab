#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
  // TODO: Create space to store the string "hello"
  // Hint: how many bytes do we need to store this string?
<<<<<<< HEAD
  char hello_str[6];
=======
  ______ hello_str[______];
>>>>>>> a7763a124fce842954452db606f5fbbdce54e92e

  // TODO: store the characters one at a time
  // Hint: don't forget the null terminator
  // Note: we use single quotes for characters
<<<<<<< HEAD
  hello_str[0] = 'h';
  hello_str[1] = 'e';
  hello_str[2] = 'l';
  hello_str[3] = 'l';
  hello_str[4] = 'o';

  // TODO: store the null terminator
  hello_str[5] = '\0';
=======
  ______ = 'h';
  ______ = 'e';
  ______ = 'l';
  ______ = 'l';
  ______ = 'o';

  // TODO: store the null terminator
  ______ = ______;
>>>>>>> a7763a124fce842954452db606f5fbbdce54e92e

  // Prints hello_str
  printf("prints hello: %s\n", hello_str);

  // TODO: print the length of hello_str
<<<<<<< HEAD
  printf("length of hello: %lu\n", strlen(hello_str));

  // TODO: create space to store the string "world"
  char world_str[6];
=======
  printf("length of hello: %lu\n", ______(hello_str));

  // TODO: create space to store the string "world"
  ______ world_str[______];
>>>>>>> a7763a124fce842954452db606f5fbbdce54e92e

  // TODO: fill in the type
  // Note: this automatically stores the string "world" in static memory
  //       but static memory is immutable, so you may need to copy it
  //       to the stack or the heap
<<<<<<< HEAD
  char* static_world_str = "world";
=======
  ______ static_world_str = "world";
>>>>>>> a7763a124fce842954452db606f5fbbdce54e92e

  // TODO: use strcpy and static_world_str to store "world" into world_str
  // Hint: strcpy takes two arguments:
  //       first the destination, then the source
<<<<<<< HEAD
  strcpy(world_str, static_world_str);
=======
  ______(______, ______);
>>>>>>> a7763a124fce842954452db606f5fbbdce54e92e

  // Prints world_str
  printf("prints world: %s\n", world_str);

  // Prints the address of world_str
  printf("address of world_str: %p\n", world_str);

  // TODO: compute the address of the letter r using world_str
<<<<<<< HEAD
  char* ptr_to_r = &world_str[2];
  printf("address of 'r': %p\n", ptr_to_r);

  // TODO: create space to store the string "hello world"
  char hello_world_str[12];

  // TODO: use strcpy and hello_str to store
  //       the string "hello" into hello_world_str
  strcpy(hello_world_str, hello_str);
=======
  ______ ptr_to_r = ____________;
  printf("address of 'r': %p\n", ptr_to_r);

  // TODO: create space to store the string "hello world"
  ______ hello_world_str[______];

  // TODO: use strcpy and hello_str to store
  //       the string "hello" into hello_world_str
  ______(______, ______);
>>>>>>> a7763a124fce842954452db606f5fbbdce54e92e

  // TODO: store the space character in "hello world" at the correct index
  // Note: a space is not the same as null terminator
  //       a null terminator is represented by '\0'
<<<<<<< HEAD
  hello_world_str[5] = ' ';

  // TODO: use strcpy, pointer arithmetic, and world_str to store
  //       the string "world" into hello_world_str
  strcpy(hello_world_str + 6, world_str);
=======
  ______ = ' ';

  // TODO: use strcpy, pointer arithmetic, and world_str to store
  //       the string "world" into hello_world_str
  ______(______ + ______, ______);
>>>>>>> a7763a124fce842954452db606f5fbbdce54e92e

  // Prints hello_world_str
  printf("prints hello world: %s\n", hello_world_str);

  return 0;
}
