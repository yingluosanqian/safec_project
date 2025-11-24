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

static int count_divisible(const Node *head, int divisor) {
    if (divisor == 0)
        return 0;
    const Node *cur = head;
    int count = 0;
    while (cur) {
        if (cur->val % divisor == 0)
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
        int divisor = (i % 7) + 1;
        total += count_divisible(head, divisor);
    }
    clock_t end = clock();
    printf("link_search04: divisible scans=%d nodes=%d total=%lld time=%.3f s\n",
           passes, iterations, total, (double)(end - start) / CLOCKS_PER_SEC);
    free_node(head);
    return 0;
}
