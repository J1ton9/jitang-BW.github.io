#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node *next;
} Node;

static Node *create_node(int data) {
    Node *node = (Node *)malloc(sizeof(Node));
    if (node == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }
    node->data = data;
    node->next = NULL;
    return node;
}

static Node *create_list(int len) {
    Node *head = create_node(0);  // dummy head node
    Node *tail = head;
    for (int i = 0; i < len; ++i) {
        int value;
        if (scanf("%d", &value) != 1) {
            fprintf(stderr, "Failed to read list value\n");
            exit(EXIT_FAILURE);
        }
        tail->next = create_node(value);
        tail = tail->next;
    }
    return head;
}

static void print_list(const Node *head) {
    const Node *curr = head->next;
    if (curr == NULL) {
        printf("\n");
        return;
    }
    while (curr != NULL) {
        printf("%d", curr->data);
        if (curr->next != NULL) {
            printf(" ");
        }
        curr = curr->next;
    }
    printf("\n");
}

static void delete_range(Node *head, int min_val, int max_val) {
    if (min_val >= max_val) {
        return;
    }
    Node *prev = head;
    Node *curr = head->next;

    while (curr != NULL && curr->data <= min_val) {
        prev = curr;
        curr = curr->next;
    }

    while (curr != NULL && curr->data < max_val) {
        Node *to_delete = curr;
        curr = curr->next;
        free(to_delete);
    }

    prev->next = curr;
}

static void free_list(Node *head) {
    Node *curr = head;
    while (curr != NULL) {
        Node *next = curr->next;
        free(curr);
        curr = next;
    }
}

int main(void) {
    int T;
    if (scanf("%d", &T) != 1) {
        return 0;
    }

    while (T--) {
        int len;
        if (scanf("%d", &len) != 1) {
            break;
        }

        Node *head = create_list(len);

        int q;
        if (scanf("%d", &q) != 1) {
            free_list(head);
            break;
        }

        for (int i = 0; i < q; ++i) {
            int type;
            if (scanf("%d", &type) != 1) {
                free_list(head);
                return 0;
            }
            if (type == 1) {
                print_list(head);
            } else if (type == 2) {
                int min_val, max_val;
                if (scanf("%d %d", &min_val, &max_val) != 2) {
                    free_list(head);
                    return 0;
                }
                delete_range(head, min_val, max_val);
            }
        }

        free_list(head);
    }

    return 0;
}
