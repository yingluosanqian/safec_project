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

static void swap_adjacent(Node *head) {
    if (!head->next)
        return;
    Node *first = head->next;
    while (first && first->next) {
        Node *second = first->next;
        int tmp = first->val;
        first->val = second->val;
        second->val = tmp;
        first = second->next;
    }
}

int main(void) {
    const int iterations = 4000;
    const int passes = 10000;
    Node *head = new_node(0);
    Node *cursor = head;
    for (int i = 0; i < iterations; i++) {
        insert(cursor, i);
        cursor = cursor->next;
    }

    clock_t start = clock();
    for (int i = 0; i < passes; i++) {
        swap_adjacent(head);
    }
    clock_t end = clock();

    double elapsed = (double)(end - start) / CLOCKS_PER_SEC;
    printf("Swapped adjacent values %d times on %d nodes in %.3f seconds\n",
           passes, iterations, elapsed);

    free_node(head);
    return 0;
}
