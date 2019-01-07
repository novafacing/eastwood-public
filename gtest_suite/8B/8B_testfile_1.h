#include <stdio.h>

int so_what(char *s) {
  if (*s) {
    return *s ^ 0x1337;
  } else {
    return 0;
  }
}

double pi() {
  return 3.14;
}

float a() {
  for (int i = 0; i < 50; i++) {
    i = i * 2;
  }

  return 3;
}
