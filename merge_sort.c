#include <stdlib.h>
#include "stack.h"
#include "merge_sort.h"

Stack merge_sort(Stack *stack){

    if (isEmpty(stack)) {
        return *stack;
    }

    int check_len;
    pop(stack, &check_len);
    if (isEmpty(stack)){
        push(stack, check_len);
        return *stack;
    }
    
    push(stack, check_len);

    Stack temp1;
    temp1.head = NULL;

    Stack temp2;
    temp2.head = NULL;

    int value;
    int count = 0;

    while (!isEmpty(stack)){
        if (count % 2 == 0){
            pop(stack, &value);
            push(&temp1, value);
        }
        else{
            pop(stack, &value);
            push(&temp2, value);
        }
        count++;
    }
    
    Stack a = merge_sort(&temp1);
    Stack b = merge_sort(&temp2);
    int val1;
    int val2;

    Stack temp;
    temp.head = NULL;
    pop(&a, &val1);
    pop(&b, &val2);
    
    if (isEmpty(&a) && isEmpty(&b)){
        if (val1 >= val2){
            push(&temp, val2);
            push(&temp, val1);
        }
        else{
            push(&temp, val1);
            push(&temp, val2);
        }
    }
    
    while (!isEmpty(&a) || !isEmpty(&b)){
        if (isEmpty(&a)){

            if (val1 > val2){
                push(&temp, val2);
                int flag = 0;

                while (!isEmpty(&b)){
                    pop(&b, &val2);
                    if (flag == 1){
                        push(&temp, val2);
                        continue;
                    }
                    if (val1 > val2){
                        push(&temp, val2);
                        continue;
                    }
                    else{
                        push(&temp, val1);
                        push(&temp, val2);
                        flag = 1;
                    }
                }
                if (flag == 0){
                    push(&temp, val1);
                }
                break;
            }

            else{
                push(&temp, val1);
            }
            
            push(&temp, val2);
            while (!isEmpty(&b)){
                pop(&b, &val2);
                push(&temp, val2);
            }
            break;
        }

        if (isEmpty(&b)){
            if (val1 >= val2){
                push(&temp, val2);
            }
            else{
                push(&temp, val1);
                int flag = 0;
                
                while (!isEmpty(&a)){
                    pop(&a, &val1);

                    if (flag == 1){
                        push(&temp, val1);
                        continue;
                    }
                    if (val2 > val1){
                        push(&temp, val1);
                        continue;
                    }
                    else{
                        push(&temp, val2);
                        push(&temp, val1);
                        flag = 1;
                    }
                }
                if (flag == 0){
                    push(&temp, val2);
                }
                break;
            }
            push(&temp, val1);
            while (!isEmpty(&a)){
                pop(&a, &val1);
                push(&temp, val1);
            }
            break;
        }

        if (val1 >= val2){
            push(&temp, val2);
            pop(&b, &val2);
        }

        else{
            push(&temp, val1);
            pop(&a, &val1);
        }
    }

    Stack ans;
    ans.head = NULL;
    int val;

    while (!isEmpty(&temp)){
        pop(&temp, &val);
        push(&ans, val);
    }

    return ans;
}