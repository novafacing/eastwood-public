#include <stdio.h>

int main() {
  int a = 0;
  int b = 1;
  int c = (a + b) * a;
  int d;
  d = (a = b) * a;

  return 0;
}
