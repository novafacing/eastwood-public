#include <stdio.h>

int main() {
  int a = 0;
  int b = 1;
  int c = (a = b) * a;

  printf("%d\n", c);

  return 0;
}
