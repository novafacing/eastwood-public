#include <stdio.h>

int main(void)
{
  int i = 0;
  for(; i < 5; i++)
  {
    printf("Hello World\n");
  }

  while(i < 10)
  {
    for(int j = i; j < 10; j++) {
      if(j % 3 == 2)
      {
        printf("%d, ", j);
      }
    }
  }

  return 0;
}
