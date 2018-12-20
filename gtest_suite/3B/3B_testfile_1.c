#include <stdio.h>
#include <stdlib.h>

struct Books {
   char  title[50];
   char  author[50];
   char  subject[100];
   int   book_id;
} book;

int main(void) {
  int a = 0;
  int b = 0;
  int c = 0;
  int d = 0;
	fscanf("%d\n%d\n%d\n%d\n", &a, &b, &c, &d);

  struct Books* book = (struct Books *)malloc(sizeof(book));
  book->book_id = a + b;
  a = a + (*book).book_id;
  book->title[0] = 'a';
  book->title[1] = 'l';

  for(int i = 0; i < a; i++) {
    printf("HELLO\n");
  }

	if (a == b) {
		return -1;
	} else if (a > b && c > d) {
		return 1;
	} else if ((a & b) || (c | d)) {
		return 2;
	}
}
