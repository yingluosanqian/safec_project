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

static void negate_values(Node *node) {
    Node *cur = node;
    while (cur) {
        cur->val = -cur->val;
        cur = cur->next;
    }
}

int main(void) {
    const int iterations = 8000;
    const int passes = 2000;

    Node *head = new_node(0);
    Node *cursor = head;
    for (int i = 0; i < iterations; i++) {
        insert(cursor, i);
        cursor = cursor->next;
    }

    clock_t start = clock();
    for (int i = 0; i < passes; i++) {
        negate_values(head);
    }
    clock_t end = clock();

    double elapsed = (double)(end - start) / CLOCKS_PER_SEC;
    printf("Negated values %d times on %d nodes in %.3f seconds\n",
           passes, iterations, elapsed);

    free_node(head);
    return 0;
}
