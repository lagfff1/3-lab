#include <stdlib.h>
#include "stack.h"

Stack merge_sort(Stack *stack){
    int len;
    size(stack, &len);  
    if (len == 1){
        return *stack;
    }

    Stack temp1;
    temp1.head = NULL;

    Stack temp2;
    temp2.head = NULL;

    int value;

    for (int i = 0; i < len / 2 + len % 2; i++){
        pop(stack, &value);
        push(&temp1, value);
    }

    for (int i = len / 2 + len % 2; i < len; i++){
        pop(stack, &value);
        push(&temp2, value);
    }
    
    int val1;
    int val2;


    for (int i = 0; i < len; i++){
        Stack a = merge_sort(&temp1);
        Stack b = merge_sort(&temp2);
        pop(&a, &val1);
        pop(&b, &val2);

        if (val1 > val2){
        }
    }
}