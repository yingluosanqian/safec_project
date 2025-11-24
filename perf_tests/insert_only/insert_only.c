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


int main(void) {
    const int iterations = 4000;
    const int passes = 8000;

    clock_t start = clock();
    for (int pass = 0; pass < passes; pass++) {
        Node *head = new_node(0);
        Node *cursor = head;
        for (int i = 0; i < iterations; i++) {
            insert(cursor, i);
            cursor = cursor->next;
        }
        free_node(head);
    }
    clock_t end = clock();

    double elapsed = (double)(end - start) / CLOCKS_PER_SEC;
    printf(
        "Inserted %d nodes per pass for %d passes in %.3f seconds\n",
        iterations,
        passes,
        elapsed);
    return 0;
}
