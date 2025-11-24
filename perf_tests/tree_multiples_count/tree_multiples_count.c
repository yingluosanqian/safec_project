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

static int count_multiples(const Node *node, int divisor) {
    if (!node || divisor == 0)
        return 0;
    int self = (node->val % divisor == 0) ? 1 : 0;
    return self + count_multiples(node->lhs, divisor)
                 + count_multiples(node->rhs, divisor);
}

int main(void) {
    const int node_count = 5000;
    const int passes = 10000;
    srand((unsigned int)time(NULL) + 32);

    Node *root = new_node(random_value());
    for (int i = 1; i < node_count; i++) {
        Node *child = new_node(random_value());
        insert_random(root, child);
    }

    clock_t start = clock();
    long long agg = 0;
    for (int i = 0; i < passes; i++) {
        int divisor = (i % 15) + 1;
        agg += count_multiples(root, divisor);
    }
    clock_t end = clock();

    double elapsed = (double)(end - start) / CLOCKS_PER_SEC;
    printf("tree_multiples_count: nodes=%d passes=%d accum=%lld time=%.3f s\n",
           node_count, passes, agg, elapsed);

    free_node(root);
    return 0;
}
