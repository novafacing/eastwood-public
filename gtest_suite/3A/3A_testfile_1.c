#include <stdio.h>

int g_temperature = 0;

int main(void) {
  int abcd = 0;
  fscanf(stdin, "%d", &abcd);

  if (abcd == 0) {
    return 1;
  } else if (abcd < 0) {
    return -1;
  } else {
    abcd += 5;
  }
  
  while (abcd != 0) {
    abcd--;

    do {
      abcd += 6;
    } while (abcd < 0);
  }

  printf("%d\n", abcd);

  return 0;
}
