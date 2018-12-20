#include <stdio.h>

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

	a = b+ c;
	b = a - d;
  c = a * c;
  d = b / c;

	if (a < b) {
		return 0;
	}

	if (a == b) {
		return -1;
	} else if (a > b && c > d) {
		return 1;
	} else if ((a & b) || (c | d)) {
		return 2;
	}
}
