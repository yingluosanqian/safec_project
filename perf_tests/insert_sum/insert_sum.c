#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct Node {
    int val;
    struct Node *next;
} Node;

static Node *new_node(int val) {
    Node *node = (Node *)malloc(sizeof(Node));
    if (!node) {
        perror("malloc");
        exit(1);
    }
    node->val = val;
    node->next = NULL;
    return node;
}

static void free_node(Node *node) {
    while (node) {
        Node *next = node->next;
        free(node);
        node = next;
    }
}

static void insert(Node *tail, int val) {
    Node *new_tail = new_node(val);
    tail->next = new_tail;
}

static int sum_list(const Node *head) {
    int sum = 0;
    const Node *cur = head;
    while (cur) {
        sum += cur->val;
        if (!cur->next) {
            break;
        }
        cur = cur->next;
    }
    return sum;
}

int main(void) {
    const int iterations = 5000;
    const int passes = 10000;

    Node *head = new_node(0);
    Node *cursor = head;

    clock_t start_insert = clock();
    for (int i = 0; i < iterations; i++) {
        insert(cursor, i);
        cursor = cursor->next;
    }
    clock_t end_insert = clock();

    clock_t start_sum = clock();
    int total = 0;
    for (int i = 0; i < passes; i++) {
        total += sum_list(head);
    }
    clock_t end_sum = clock();

    double insert_elapsed = (double)(end_insert - start_insert) / CLOCKS_PER_SEC;
    double sum_elapsed = (double)(end_sum - start_sum) / CLOCKS_PER_SEC;

    printf("Inserted %d nodes in %.3f seconds\n", iterations, insert_elapsed);
    printf(
        "Summed list %d times (total=%d) in %.3f seconds\n",
        passes,
        total,
        sum_elapsed);

    free_node(head);
    return 0;
}
