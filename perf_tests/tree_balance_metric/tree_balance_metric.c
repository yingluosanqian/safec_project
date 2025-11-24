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

static int balance_metric(const Node *node, int *max_diff) {
    if (!node)
        return 0;
    int left_size = balance_metric(node->lhs, max_diff);
    int right_size = balance_metric(node->rhs, max_diff);
    int diff = left_size - right_size;
    if (diff < 0)
        diff = -diff;
    if (diff > *max_diff)
        *max_diff = diff;
    return left_size + right_size + 1;
}

int main(void) {
    const int node_count = 4000;
    const int passes = 10000;
    srand((unsigned int)time(NULL) + 16);

    Node *root = new_node(random_value());
    for (int i = 1; i < node_count; i++) {
        Node *child = new_node(random_value());
        insert_random(root, child);
    }

    clock_t start = clock();
    int best = 0;
    for (int i = 0; i < passes; i++) {
        best = 0;
        balance_metric(root, &best);
    }
    clock_t end = clock();

    double elapsed = (double)(end - start) / CLOCKS_PER_SEC;
    printf("tree_balance_metric: nodes=%d passes=%d best_diff=%d time=%.3f s\n",
           node_count, passes, best, elapsed);

    free_node(root);
    return 0;
}
