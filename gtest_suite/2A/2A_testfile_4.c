#include <stdio.h>

struct node {
  struct node *left_node;
  struct node *right_node;
  int temperature;
} node;

int main(void) {
  struct node* head = (struct node*)malloc(sizeof(struct node));
  head->left_node = (struct node*)malloc(sizeof(struct node));
  head->left_node->left_node = (struct node*)malloc(sizeof(struct node));
  
  int temp = head->left_node->
                 left_node->
                 temperature;

  return 0;
}
