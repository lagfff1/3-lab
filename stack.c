#include "stack.h"
#include <stdlib.h>

int push(Stack *stack, int x){\
    if (stack == NULL){
        return 0;
    }

    Node * p = malloc(sizeof(Node));
    if (p == NULL){
        return 0;
    }

    p->next = stack->head;
    p->data = x;
    stack->head = p;
    return 1;
}

int pop(Stack *stack, int *val){
    if (stack->head == NULL){
        return 0;
    }
    Node * p = stack->head;
    stack->head = p->next;
    *val = p->data; 
    free(p);
    return 1;
}

int isEmpty(Stack *stack){
    if (stack->head == NULL){
        return 1;
    }
    return 0;
}

void deleteStack(Stack *stack){
    int val;
    while (stack->head != NULL){
        pop(stack, &val);
    }
}

int size(Stack *stack,int *len){
    if (stack == NULL){
        return 0;
    }
    Stack temp;
    temp.head = NULL;

    int val;
    int count = 0;

    while (!isEmpty(stack)){
        pop(stack, &val);
        push(&temp, val);
        count++;
    }
    *len = count;

    while (!isEmpty(&temp)){
        pop(&temp, &val);
        push(stack, val);
    }

    return 1;
}

int getElement(Stack *stack, int i){
    Node * p = stack->head;
    Stack temp;
    temp.head = NULL;

    int val;
    for (int j = 0; j < i; j++ ){
        pop(stack, &val);
        if (!push(&temp, val)){
            return 0;
        }
        p = stack->head;
    }
    
    int ans = p->data;
    for (int j = 0; j < i; j++){
        if (!push(stack, temp.head->data)){
            return 0;
        }
        pop(&temp, &val);
    }

    return ans;
}