#include "stack.h"

#include <stdlib.h>

struct stack_node* init(int data) {
    struct stack_node* top = (struct stack_node*)malloc(sizeof(struct stack_node));
    if (top != NULL) {
        top->data = data;
        top->next = NULL;
    }
    return top;
}

struct stack_node* push(struct stack_node* top, int data) {
    struct stack_node* new_node = init(data);
    if (new_node != NULL) {
        new_node->next = top;
    }
    return new_node;
}

int pop(struct stack_node** top) {
    int data = 0;
    if (top != NULL && *top != NULL) {
        struct stack_node* temp = *top;
        data = temp->data;
        *top = (*top)->next;
        free(temp);
    }
    return data;
}

void destroy(struct stack_node* top) {
    struct stack_node* current = top;
    struct stack_node* next_node = NULL;

    while (current != NULL) {
        next_node = current->next;
        free(current);
        current = next_node;
    }
}