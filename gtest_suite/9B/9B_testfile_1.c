#include <stdio.h>

int main() {
  FILE * fin;
  if (fin = fopen("example_file", "r")) {
    printf("YAY");
  }

  FILE * fout = fopen("example_two", "w");

  int a = 0;
  int b = 3;
  fclose(fout);
  for (int i = 0; i < a + b; i++) {
    printf("Hello\n");
  }

  fclose(fin);
  
  int d = 2;
  fout = NULL;
  int e = 3;
  for (int i = 0; i < e + d; i++) {
    printf("BYE\n");
  }

  fin = NULL;

  int f = 2;
}
