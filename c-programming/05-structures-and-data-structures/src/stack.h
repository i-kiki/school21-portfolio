#ifndef STACK_H
#define STACK_H

struct stack_node {
    int data;
    struct stack_node* next;
};

struct stack_node* init(int data);
struct stack_node* push(struct stack_node* top, int data);
int pop(struct stack_node** top);
void destroy(struct stack_node* top);

#endif