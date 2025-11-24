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

static int count_path_sum_exceed(const Node *node, long long acc, long long limit) {
    if (!node)
        return 0;
    acc += node->val;
    if (!node->lhs && !node->rhs)
        return acc > limit;
    return count_path_sum_exceed(node->lhs, acc, limit) + count_path_sum_exceed(node->rhs, acc, limit);
}

int main(void) {
    const int node_count = 5000;
    const int passes = 10000;
    srand((unsigned int)time(NULL) + 17);
    Node *root = new_node(random_value());
    for (int i = 1; i < node_count; i++) {
        Node *node = new_node(random_value());
        insert_random(root, node);
    }
    clock_t start = clock();
    long long total = 0;
    for (int i = 0; i < passes; i++) {
        long long limit = (long long)(i * 100);
        total += count_path_sum_exceed(root, 0, limit);
    }
    clock_t end = clock();
    printf("tree_path_sum_exceed: nodes=%d passes=%d total=%lld time=%.3f s",
           node_count, passes, total, (double)(end - start) / CLOCKS_PER_SEC);
    free_node(root);
    return 0;
}
