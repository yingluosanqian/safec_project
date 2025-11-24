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

static int count_nodes(const Node *head) {
    int count = 0;
    const Node *cur = head;
    while (cur) {
        count++;
        if (!cur->next) {
            break;
        }
        cur = cur->next;
    }
    return count;
}

int main(void) {
    const int iterations = 5000;
    const int passes = 5000;

    Node *head = new_node(0);
    Node *cursor = head;
    for (int i = 0; i < iterations; i++) {
        insert(cursor, i);
        cursor = cursor->next;
    }

    clock_t start = clock();
    int last = 0;
    for (int i = 0; i < passes; i++) {
        last = count_nodes(head);
    }
    clock_t end = clock();

    double elapsed = (double)(end - start) / CLOCKS_PER_SEC;
    printf(
        "Counted %d nodes (%d passes) in %.3f seconds\n",
        last,
        passes,
        elapsed);

    free_node(head);
    return 0;
}
