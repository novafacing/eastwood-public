#include <stdio.h>

int g_temperature = 0;

int main(void) {
  int abcd = 0;

  printf("Hello, This is a line of code that is almost too long but isn't \n");
  // A comment that is also almost too longgggggggggggggggggggggggggggggggggggg
  //
  
  fread(&abcd, sizeof(double),
        1, stdin);

  return 0;
}
