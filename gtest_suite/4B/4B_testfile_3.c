#include <stdio.h>

int main(void) {
  printf("Hello %s, my name is %s\n", "CS240 Student",
         "your favorite TA");

  int variable_name_a = 0;
  int variable_name_b = 1;
  int variable_name_c = 2;
  int variable_name_d = 3;
  int variable_name_e = 3;
  int variable_name_f = 3;
  int variable_name_g = 3;

  a_complex_function(variable_name_a, variable_name_b,
                     variable_name_c);

  return 0;
}

int a_complex_function(int a, int b, int c) {
  return a + b + c;
}
