#include "stack.h"

#include <stdio.h>
#include <stdlib.h>

#define SUCCESS 1
#define FAIL 0

int test_push(void);
int test_pop(void);

int main() {
    int push_result = test_push();
    int pop_result = test_pop();

    if (push_result == SUCCESS) {
        printf("push: SUCCESS\n");
    } else {
        printf("push: FAIL\n");
    }

    if (pop_result == SUCCESS) {
        printf("pop: SUCCESS\n");
    } else {
        printf("pop: FAIL\n");
    }

    return 0;
}

int test_push(void) {
    int status = FAIL;
    struct stack_node* top = init(10);

    if (top != NULL) {
        top = push(top, 20);
        // Проверяем, что новый элемент стал вершиной (20), а за ним идет предыдущий (10)
        if (top != NULL && top->data == 20 && top->next != NULL && top->next->data == 10) {
            status = SUCCESS;
        }
        destroy(top);
    }
    return status;
}

int test_pop(void) {
    int status = FAIL;
    struct stack_node* top = init(10);

    if (top != NULL) {
        top = push(top, 20);
        if (top != NULL) {
            int popped_value = pop(&top);
            // Проверяем, что вытащили 20, а новой вершиной стала 10
            if (popped_value == 20 && top != NULL && top->data == 10) {
                status = SUCCESS;
            }
        }
        destroy(top);
    }
    return status;
}