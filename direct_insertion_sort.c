#include <stdio.h>
#include <stdlib.h>
#include "stack.h"
#include "direct_insertion_sort.h"

int direct_insertion_sort(Stack *stack){
    Stack temp;
    temp.head = NULL;

    if (stack == NULL){
        return 0;
    }
    if (stack->head == NULL){
        return 0;
    }

    int val1;
    pop(stack,&val1);
    push(&temp, val1);

    while (!isEmpty(stack)){
        int val2;
        pop(stack, &val2);
        if (val1 <= val2){
            push(&temp, val2);
            val1 = val2;
        }

        else{
            Stack temp2;
            temp2.head = NULL;
            pop(&temp, &val1);

            while (val1 > val2){

                if (isEmpty(&temp)){
                    push(&temp, val2);
                    push(&temp, val1);
                    while (!isEmpty(&temp2)){
                        pop(&temp2, &val1);
                        push(&temp, val1);
                    }
                    break;
                }
                
                push(&temp2, val1);
                pop(&temp, &val1);

                if (val1 <= val2){
                    push(&temp, val1);
                    push(&temp, val2);
                    while (!isEmpty(&temp2)){
                        pop(&temp2, &val1);
                        push(&temp, val1);
                    }
                    pop(&temp, &val1);
                    push(&temp, val1);
                    break;
                }
            }
        }
    }

    while (!isEmpty(&temp)){
        pop(&temp, &val1);
        push(stack, val1);
    }

    return 1;
}