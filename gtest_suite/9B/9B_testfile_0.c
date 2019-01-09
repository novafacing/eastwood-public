#include <stdio.h>

int main() {
  FILE * fin = fopen("example_file", "r");

  int a = 0;
  int b = 3;
  for (int i = 0; i < a + b; i++) {
    printf("Hello\n");
  }

  fclose(fin);
  
  int d = 2;
  int e = 3;
  for (int i = 0; i < e + d; i++) {
    printf("BYE\n");
  }

  fin = NULL;

  int f = 2;
}
