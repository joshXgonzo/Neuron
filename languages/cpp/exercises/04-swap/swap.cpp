#include <iostream>
#include <cstdio>


void cpp_swap(int& a, int& b) {
  int temp = a;
  a = b;
  b = temp;
}

void c_swap(int* a, int* b) {
  int temp = *a;
  *a = *b;
  *b = temp;
}

int main () {
  int a = 5, b = 7;
  c_swap(&a, &b);
  // should print 7 , 5
  printf("%d, %d\n", a, b);

  int c = 10, d = 11;

  cpp_swap(c, d);

  printf("%d, %d\n", c, d);
  // should print 11, 10
  return 0;
}