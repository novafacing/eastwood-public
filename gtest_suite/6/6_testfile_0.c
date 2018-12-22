#include <stdio.h>

int main(void) {
  int a = 0;
  int b = 1;
  int c = 2;
  int d = 3;

  if(b < 5) {
    return 1;
  } else {
    while(c++ < 5) {
      do {
        printf("YAY\n");
      } while (d++ < 5);
    }
  }

  return 0;
}
