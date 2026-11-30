#ifndef STACK_H
#define STACK_H

typedef struct Node{
    int data;
    struct Node * next;
}Node;

typedef struct Stack{
    Node * head;
}Stack;

void push(Stack *stack, int value);
int pop(Stack *stack, int *value);
int peek(Stack *stack, int *value);
int isEmpty(Stack *stack);
int getElement(Stack *stack, int index, int *value);
void deleteStack(Stack *stack);

#endif