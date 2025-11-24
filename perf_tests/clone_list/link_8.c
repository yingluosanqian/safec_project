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

static Node *clone_list(const Node *head) {
    if (!head)
        return NULL;
    Node *copy = new_node(head->val);
    Node *cursor = copy;
    const Node *cur = head;
    while (cur) {
        insert(cursor, cur->val);
        cursor = cursor->next;
        if (!cur->next)
            break;
        cur = cur->next;
    }
    return copy;
}

int main(void) {
    const int iterations = 7000;
    Node *head = new_node(0);

    Node *cursor = head;
    for (int i = 0; i < iterations; i++) {
        insert(cursor, i);
        cursor = cursor->next;
    }

    clock_t start_clone = clock();
    for (int i = 0; i < 5000; i++) {
        Node *copy = clone_list(head);
        free_node(copy);
    }
    clock_t end_clone = clock();

    double elapsed = (double)(end_clone - start_clone) / CLOCKS_PER_SEC;
    printf("Cloned %d nodes in %.3f seconds\n", iterations, elapsed);

    free_node(head);
    return 0;
}
