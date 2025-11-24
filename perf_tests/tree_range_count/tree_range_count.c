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

static int random_value(void) {
    return (int)(rand() - RAND_MAX / 2);
}

static int count_in_range(const Node *node, int low, int high) {
    if (!node)
        return 0;
    int self = (node->val >= low && node->val <= high) ? 1 : 0;
    return self + count_in_range(node->lhs, low, high) + count_in_range(node->rhs, low, high);
}

int main(void) {
    const int node_count = 5000;
    const int passes = 10000;
    srand((unsigned int)time(NULL) + 15);
    Node *root = new_node(random_value());
    for (int i = 1; i < node_count; i++) {
        Node *node = new_node(random_value());
        insert_random(root, node);
    }
    clock_t start = clock();
    long long total = 0;
    for (int i = 0; i < passes; i++) {
        int low = (i * 7) % node_count;
        int high = low + 100;
        total += count_in_range(root, low, high);
    }
    clock_t end = clock();
    printf("tree_range_count: nodes=%d passes=%d accum=%lld time=%.3f s",
           node_count, passes, total, (double)(end - start) / CLOCKS_PER_SEC);
    free_node(root);
    return 0;
}
