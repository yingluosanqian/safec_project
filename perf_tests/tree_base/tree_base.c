#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct Node {
  int val;
  struct Node *lhs;
  struct Node *rhs;
} Node;

static Node *new_node(int val) {
  Node *node = (Node *)malloc(sizeof(Node));
  if (!node) {
    perror("malloc");
    exit(1);
  }
  node->val = val;
  node->lhs = NULL;
  node->rhs = NULL;
  return node;
}

static void free_node(Node *node) {
  if (!node)
    return;
  free_node(node->lhs);
  free_node(node->rhs);
  free(node);
}

static void insert_random(Node *root, Node *child) {
  Node *cur = root;
  while (1) {
    int dir = rand() & 1;
    if (dir == 0) {
      if (!cur->lhs) {
        cur->lhs = child;
        return;
      }
      cur = cur->lhs;
    } else {
      if (!cur->rhs) {
        cur->rhs = child;
        return;
      }
      cur = cur->rhs;
    }
  }
}

static int random_value(void) { return (int)(rand() - RAND_MAX / 2); }

int main(void) {
  for (int i = 0; i < 3000; i++) {

    const int node_count = 10000;
    srand((unsigned int)time(NULL));
    Node *root = new_node(random_value());
    for (int i = 1; i < node_count; i++) {
      Node *node = new_node(random_value());
      insert_random(root, node);
    }
    printf("Random binary tree with %d nodes constructed.", node_count);
    free_node(root);
  }
  return 0;
}
