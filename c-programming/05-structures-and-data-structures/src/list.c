#include "list.h"

#include <stdlib.h>

struct node* init(struct door door) {
    struct node* new_node = (struct node*)malloc(sizeof(struct node));
    if (new_node != NULL) {
        new_node->door = door;
        new_node->next = NULL;
    }
    return new_node;
}

struct node* add_door(struct node* elem, struct door door) {
    struct node* new_node = NULL;
    if (elem != NULL) {
        new_node = init(door);
        if (new_node != NULL) {
            new_node->next = elem->next;
            elem->next = new_node;
        }
    }
    return new_node;
}

struct node* find_door(int door_id, struct node* root) {
    struct node* result = NULL;
    struct node* current = root;
    int found = 0;

    while (current != NULL && found == 0) {
        if (current->door.id == door_id) {
            result = current;
            found = 1;
        }
        current = current->next;
    }
    return result;
}

struct node* remove_door(struct node* elem, struct node* root) {
    struct node* result_root = root;

    if (root != NULL && elem != NULL) {
        if (root == elem) {
            result_root = root->next;
            free(root);
        } else {
            struct node* current = root;
            int removed = 0;

            while (current->next != NULL && removed == 0) {
                if (current->next == elem) {
                    current->next = elem->next;
                    free(elem);
                    removed = 1;
                } else {
                    current = current->next;
                }
            }
        }
    }
    return result_root;
}

void destroy(struct node* root) {
    struct node* current = root;
    struct node* next_node = NULL;

    while (current != NULL) {
        next_node = current->next;
        free(current);
        current = next_node;
    }
}