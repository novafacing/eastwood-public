#include <stdio.h>

int main() {
  FILE * fin = fopen("file", "r");

  int a = 2 * 13;
  int b = 3 * a;

  fin = NULL;

  int c = 0;
  for (int i = 0; i < a; i++) {
    printf("HAI");
  }

  if (1 == 2) {
    printf("WHY");
  }
}
