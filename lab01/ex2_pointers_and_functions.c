#include <stdio.h>

void add_one(int input) {
  input += 1;
}

// TODO: create a pointer to input
<<<<<<< HEAD
void add_one_pointer(int* input) {
  // TODO: add one to the integer that input points to
  *input += 1;
}

// TODO: create a pointer to a pointer to input
void add_one_double_ptr(int** input) {
  // TODO: add one to the integer that input doubly points to
  **input += 1;
=======
void add_one_pointer(______ input) {
  // TODO: add one to the integer that input points to
  ________ += 1;
}

// TODO: create a pointer to a pointer to input
void add_one_double_ptr(______ input) {
  // TODO: add one to the integer that input doubly points to
  ________ += 1;
>>>>>>> a7763a124fce842954452db606f5fbbdce54e92e
}

int main() {
  // Assign x (an integer) to 5
  int x = 5;

  // Call add_one on x
  add_one(x);

  // This line should print 5
  // Why doesn't this work?
  printf("add_one: %d\n", x);

  // Let's try using add_one_pointer

  // TODO: use add_one_pointer to increment x
  // Hint: compare the type of x with the type of the argument
  //       for add_one_pointer
<<<<<<< HEAD
  add_one_pointer(&x);
=======
  add_one_pointer(______);
>>>>>>> a7763a124fce842954452db606f5fbbdce54e92e

  // This line should print 6
  printf("add_one_pointer: %d\n", x);

  // TODO: Let's save the pointer to x in y
<<<<<<< HEAD
  int* y = &x;

  // TODO: use add_one_double_ptr to increment x again, using the pointer we just made
  add_one_double_ptr(&y);
=======
  ______ y = ______;

  // TODO: use add_one_double_ptr to increment x again, using the pointer we just made
  add_one_double_ptr(______);
>>>>>>> a7763a124fce842954452db606f5fbbdce54e92e

  // This line should print 7
  printf("add_one_double_ptr: %d\n", x);

  return 0;
}
