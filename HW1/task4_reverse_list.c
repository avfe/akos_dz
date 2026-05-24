#include <stdio.h>
#include <stdlib.h>

struct Node {
    int value;
    struct Node *next;
};

static void free_list(struct Node *head)
{
    while (head != NULL) {
        struct Node *next = head->next;
        free(head);
        head = next;
    }
}

static struct Node *reverse_list(struct Node *head)
{
    struct Node *previous = NULL;
    struct Node *current = head;

    while (current != NULL) {
        struct Node *next = current->next;
        current->next = previous;
        previous = current;
        current = next;
    }

    return previous;
}

int main(void)
{
    struct Node *head = NULL;
    struct Node *tail = NULL;
    int value;

    while (scanf("%d", &value) == 1 && value != 0) {
        struct Node *node = malloc(sizeof(*node));
        if (node == NULL) {
            free_list(head);
            return 1;
        }

        node->value = value;
        node->next = NULL;

        if (head == NULL) {
            head = node;
        } else {
            tail->next = node;
        }
        tail = node;
    }

    head = reverse_list(head);

    for (struct Node *current = head; current != NULL; current = current->next) {
        if (current != head) {
            printf(" ");
        }
        printf("%d", current->value);
    }
    printf("\n");

    free_list(head);
    return 0;
}
