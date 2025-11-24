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

static int first_greater_preorder(const Node *node, int target) {
    if (!node)
        return -1;
    if (node->val > target)
        return node->val;
    int left = first_greater_preorder(node->lhs, target);
    if (left != -1)
        return left;
    return first_greater_preorder(node->rhs, target);
}

int main(void) {
    const int node_count = 5000;
    const int passes = 10000;
    srand((unsigned int)time(NULL) + 10);

    Node *root = new_node(random_value());
    for (int i = 1; i < node_count; i++) {
        Node *child = new_node(random_value());
        insert_random(root, child);
    }

    clock_t start = clock();
    long long agg = 0;
    for (int i = 0; i < passes; i++)
        agg += first_greater_preorder(root, (i * 23) % node_count);
    clock_t end = clock();

    double elapsed = (double)(end - start) / CLOCKS_PER_SEC;
    printf("tree_first_greater: nodes=%d passes=%d agg=%lld time=%.3f s\n",
           node_count, passes, agg, elapsed);

    free_node(root);
    return 0;
}
