#include <stdio.h>

int so_what(char *s) {
  if (*s) {
    return *s ^ 0x1337;
  }
}
