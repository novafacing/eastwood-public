#include <stdio.h>

int main(void) {
  if (1 == 2) {
    return -1;
  }

  for (int i = 0; i < 5; i++) {
    printf("Hello World\n");
  }

  while (2 < 1) {
    printf("The world is broken\n");
  }

  return 0;
}
