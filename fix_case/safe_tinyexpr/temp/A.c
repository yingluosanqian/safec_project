
#include "stdio.h"


int add(int, int);


void func() {
  int a = 1;
  int b = 2;
  int c = add(a, b);
  printf("c = %d\n", c);
}


