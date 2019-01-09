#include <stdio.h>
#include <stdlib.h>

int main() {
  int * arr = (int *)malloc(4 * sizeof(int));

  int a = 0;
  int b = 2;

  free(arr);

  if (a == b) {
    printf("THING");
  }

  arr = NULL;

  int c = 3;
  for (int i = 0; i < c; i++) {
    printf("THREE");
  }
}
