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

static long long inorder_checksum(const Node *node, long long *idx) {
    if (!node)
        return 0;
    long long sum = inorder_checksum(node->lhs, idx);
    sum += node->val * (*idx);
    (*idx)++;
    sum += inorder_checksum(node->rhs, idx);
    return sum;
}

int main(void) {
    const int node_count = 5000;
    const int passes = 10000;
    srand((unsigned int)time(NULL) + 20);

    Node *root = new_node(random_value());
    for (int i = 1; i < node_count; i++) {
        Node *child = new_node(random_value());
        insert_random(root, child);
    }

    clock_t start = clock();
    long long checksum = 0;
    for (int i = 0; i < passes; i++) {
        long long idx = 1;
        checksum = inorder_checksum(root, &idx);
    }
    clock_t end = clock();

    double elapsed = (double)(end - start) / CLOCKS_PER_SEC;
    printf("tree_inorder_checksum: nodes=%d passes=%d checksum=%lld time=%.3f s\n",
           node_count, passes, checksum, elapsed);

    free_node(root);
    return 0;
}
