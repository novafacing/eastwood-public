#include <stdio.h>

int main(void) {
  int a = 0;
  int b = 1;
  int c = 2;
  int d = 3;

  do {
    printf("YAY\n");
  } while (d++ < 5 && a++ < 1);

  return 0;
}
