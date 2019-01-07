#include <stdio.h>

double compute_average(int a, int b, int c) {
  double average = 0.0;
  if (a == b) {
    /* Comment that is important */

    average = a * b + c;
  } else {
    average = a + b * c;

    /* Other comment */
      /* Another section of "Other comment */

    average *= 2;
  }

  return average;
} /* compute_average() */
