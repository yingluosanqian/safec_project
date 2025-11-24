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

static int count_range(const Node *head, int low, int high) {
    const Node *cur = head;
    int count = 0;
    while (cur) {
        if (cur->val >= low && cur->val <= high)
            count++;
        cur = cur->next;
    }
    return count;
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
    long long total = 0;
    for (int i = 0; i < passes; i++) {
        int low = (i * 5) % iterations;
        int high = low + iterations / 10;
        total += count_range(head, low, high);
    }
    clock_t end = clock();
    printf("link_search09: range queries=%d nodes=%d total=%lld time=%.3f s\n",
           passes, iterations, total, (double)(end - start) / CLOCKS_PER_SEC);
    free_node(head);
    return 0;
}
