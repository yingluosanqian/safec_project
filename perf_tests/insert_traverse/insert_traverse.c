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

static void traverse_list(const Node *head, int passes) {
    for (int i = 0; i < passes; i++) {
        const Node *cur = head;
        while (cur) {
            volatile int sink = cur->val;
            (void)sink;
            if (!cur->next) {
                break;
            }
            cur = cur->next;
        }
    }
}

int main(void) {
    const int iterations = 4000;
    const int passes = 10000;

    Node *head = new_node(0);
    Node *cursor = head;

    clock_t start_insert = clock();
    for (int i = 0; i < iterations; i++) {
        insert(cursor, i);
        cursor = cursor->next;
    }
    clock_t end_insert = clock();

    clock_t start_traverse = clock();
    traverse_list(head, passes);
    clock_t end_traverse = clock();

    double insert_elapsed = (double)(end_insert - start_insert) / CLOCKS_PER_SEC;
    double traverse_elapsed =
        (double)(end_traverse - start_traverse) / CLOCKS_PER_SEC;

    printf("Inserted %d nodes in %.3f seconds\n", iterations, insert_elapsed);
    printf(
        "Traversed list %d times in %.3f seconds\n",
        passes,
        traverse_elapsed);

    free_node(head);
    return 0;
}
