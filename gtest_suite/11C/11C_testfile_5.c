#include <stdio.h>

int main() {
  int a = 0;
  int b = 1;
  int c = (a + b) * a;
  int d;

  while ((d = c + a) + (c = 12 + b)) {
    printf("LOL\n");
  }

  return 0;
}
