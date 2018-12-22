#include <stdio.h>

int main(void) {
  int a = 5;
  int b = 6;
  int c = 12;

  for(int i = (a, b); i < c; i = (b, c)) {
    printf("%d,%f,%d\n", (a, c), 3.2, 14);
  }

  return (a, b, c, 0);
}
