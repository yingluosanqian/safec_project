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

static int max_gap(const Node *head) {
    const Node *cur = head;
    if (!cur)
        return 0;
    int prev = cur->val;
    int gap = 0;
    cur = cur->next;
    while (cur) {
        int diff = cur->val - prev;
        if (diff > gap)
            gap = diff;
        prev = cur->val;
        cur = cur->next;
    }
    return gap;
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
    int gap = 0;
    for (int i = 0; i < passes; i++) {
        gap = max_gap(head);
    }
    clock_t end = clock();
    printf("link_search07: max gap=%d nodes=%d passes=%d time=%.3f s\n",
           gap, iterations, passes, (double)(end - start) / CLOCKS_PER_SEC);
    free_node(head);
    return 0;
}
