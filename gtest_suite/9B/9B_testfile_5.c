#include <stdio.h>

int main() {
  FILE * fin = fopen("file", "r");

  int a = 2 * 13;
  int b = 3 * a;

  int c = 0;
  for (int i = 0; i < a; i++) {
    printf("HAI");
  }

  fclose(fin);
  
  b = a * 4;
  while (2 > b) {
    printf("IMPOSSIBLE");
  }

  if (1 == 2) {
    printf("WHY");
    fin = NULL;
  }

}
