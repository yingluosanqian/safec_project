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

static long long sum_depth_parity(const Node *node, int depth, int parity) {
    if (!node)
        return 0;
    long long add = (depth % 2 == parity) ? node->val : 0;
    return add + sum_depth_parity(node->lhs, depth + 1, parity)
               + sum_depth_parity(node->rhs, depth + 1, parity);
}

int main(void) {
    const int node_count = 5000;
    const int passes = 10000;
    srand((unsigned int)time(NULL) + 11);

    Node *root = new_node(random_value());
    for (int i = 1; i < node_count; i++) {
        Node *child = new_node(random_value());
        insert_random(root, child);
    }

    clock_t start = clock();
    long long total = 0;
    for (int i = 0; i < passes; i++)
        total = sum_depth_parity(root, 0, 0);
    clock_t end = clock();

    double elapsed = (double)(end - start) / CLOCKS_PER_SEC;
    printf("tree_sum_even_depth: nodes=%d passes=%d sum=%lld time=%.3f s\n",
           node_count, passes, total, elapsed);

    free_node(root);
    return 0;
}
