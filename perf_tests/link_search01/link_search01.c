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

static int contains_value(const Node *head, int target) {
    const Node *cur = head;
    while (cur) {
        if (cur->val == target)
            return 1;
        cur = cur->next;
    }
    return 0;
}

int main(void) {
    const int iterations = 5000;
    const int passes = 10000;
    Node *head = new_node(-1);
    Node *cursor = head;
    for (int i = 0; i < iterations; i++) {
        insert(cursor, i);
        cursor = cursor->next;
    }
    clock_t start = clock();
    int hits = 0;
    for (int i = 0; i < passes; i++) {
        if (contains_value(head, i % iterations))
            hits++;
    }
    clock_t end = clock();
    printf("link_search01: %d contain checks on %d nodes => %d hits in %.3f seconds\n",
           passes, iterations, hits, (double)(end - start) / CLOCKS_PER_SEC);
    free_node(head);
    return 0;
}
