#include <stdio.h>

int main() {
  int a = 0;
  int b = 1;
  int c = (a + b) * a;
  int d;
  d = (a + b) * c;

  if ((d = c + a) == 12) {
    printf("LOL\n");
  }

  for (int i = 0; i < 15; i++) {
    printf("HI\n");
  }

  while ((d--) > 0) {
    printf("BYE\n");
  }

  do {
    printf(":)\n");
  } while ((d--) > 0);

  return 0;
}
