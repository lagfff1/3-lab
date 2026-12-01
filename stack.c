#include "stack.h"
#include <stdlib.h>

void push(Stack *stack, int x){
    Node * p = malloc(sizeof(Node));
    if (p == NULL){
        return;
    }
    p->next = stack->head;
    p->data = x;
    stack->head = p;
}

int pop(Stack *stack){
    if (stack->head == NULL){
        return 0;
    }
    Node * p = stack->head;
    stack->head = p->next;
    free(p);
    return 1;
}

int peek(Stack *stack){
    return stack->head->data;
}

int isEmpty(Stack *stack){
    if (stack->head == NULL){
        return 1;
    }
    return 0;
}

void deleteStack(Stack *stack){
    while (stack->head != NULL){
        pop(stack);
    }
}

int size(Stack *stack){
    if (stack->head == NULL){
        return 0;
    }

    int count = 0;
    for (Node * p = stack->head; p != NULL; p = p->next){
        count++;
    }
    return count;
}

int getElement(Stack *stack, int i){
    Node * p = stack->head;
    Stack temp;
    temp.head = NULL;

    for (int j = 0; j < i; j++ ){
        push(&temp, p->data);
        pop(stack);
        p = stack->head;
    }
    
    int ans = p->data;
    for (int j = 0; j < i; j++){
        push(stack, temp.head->data);
        pop(&temp);
    }

    return ans;
}