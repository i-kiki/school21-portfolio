#include "list.h"

#include <stdio.h>
#include <stdlib.h>

#define SUCCESS 1
#define FAIL 0

int test_add_door(void);
int test_remove_door(void);

int main() {
    int add_result = test_add_door();
    int remove_result = test_remove_door();

    if (add_result == SUCCESS) {
        printf("add_door: SUCCESS\n");
    } else {
        printf("add_door: FAIL\n");
    }

    if (remove_result == SUCCESS) {
        printf("remove_door: SUCCESS\n");
    } else {
        printf("remove_door: FAIL\n");
    }

    return 0;
}

int test_add_door(void) {
    int status = FAIL;
    struct door d1 = {1, 0};
    struct door d2 = {2, 1};

    struct node* root = init(d1);
    if (root != NULL) {
        struct node* new_elem = add_door(root, d2);
        if (new_elem != NULL && root->next == new_elem && new_elem->door.id == 2) {
            status = SUCCESS;
        }
        destroy(root);
    }
    return status;
}

int test_remove_door(void) {
    int status = FAIL;
    struct door d1 = {1, 0};
    struct door d2 = {2, 1};

    struct node* root = init(d1);
    if (root != NULL) {
        struct node* new_elem = add_door(root, d2);
        if (new_elem != NULL) {
            root = remove_door(new_elem, root);
            if (root != NULL && root->next == NULL) {
                status = SUCCESS;
            }
        }
        destroy(root);
    }
    return status;
}