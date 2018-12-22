#include <stdio.h>

int main(void) {
  printf("Hello %s, my name is %s\n, welcome to CS240!", "CS240 Student",
         "your favorite TA");

  int variable_name_a = 0;
  int variable_name_b = 1;
  int variable_name_c = 2;
  int variable_name_d = 3;
  int variable_name_e = 3;
  int variable_name_f = 3;
  int variable_name_g = 3;

  a_complex_function(variable_name_a, variable_name_b, variable_name_c,
                     variable_name_d, variable_name_e, variable_name_f,
                     variable_name_g);

  return 0;
}

int a_complex_function(int a, int b, int c, int d, int e, int f, int g) {
  return a + b + c + d + e + f + g;
}
