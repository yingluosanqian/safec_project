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

static int max_path_sum_helper(const Node *node, int *best) {
    if (!node)
        return 0;
    int left = max_path_sum_helper(node->lhs, best);
    int right = max_path_sum_helper(node->rhs, best);
    if (left < 0)
        left = 0;
    if (right < 0)
        right = 0;
    int local = node->val + left + right;
    if (local > *best)
        *best = local;
    return node->val + (left > right ? left : right);
}

static int max_path_sum(const Node *node) {
    int best = -2147483648;
    max_path_sum_helper(node, &best);
    return best;
}

int main(void) {
    const int node_count = 5000;
    const int passes = 10000;
    srand((unsigned int)time(NULL) + 30);

    Node *root = new_node(random_value());
    for (int i = 1; i < node_count; i++) {
        Node *child = new_node(random_value());
        insert_random(root, child);
    }

    clock_t start = clock();
    int best = 0;
    for (int i = 0; i < passes; i++)
        best = max_path_sum(root);
    clock_t end = clock();

    double elapsed = (double)(end - start) / CLOCKS_PER_SEC;
    printf("tree_max_path_sum: nodes=%d passes=%d best=%d time=%.3f s\n",
           node_count, passes, best, elapsed);

    free_node(root);
    return 0;
}
