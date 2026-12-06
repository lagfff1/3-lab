#include "file.h"
#include <stdio.h>

int file_read_results(const char *filename, Stack * original, Stack *sorted){
    FILE *file = fopen(filename, "r");
    if (file == NULL){
        return 0;
    }

    Stack temp_original;
    Stack temp_sorted;
    temp_sorted.head = NULL;
    temp_original.head = NULL;

    int ch;
    int val = 0;
    int flag = 0;
    int sign = 1;
    int last_digit = 0;

    while ((ch = fgetc(file)) != EOF){

        if (ch == '!'){
            flag = 1;
            continue;
        }

        if (ch == ' ' || ch == '\n'){
            val *= sign;
            if (last_digit == 1){
                if (flag == 0){
                    if (!push(&temp_original, val)){
                        deleteStack(&temp_original);
                        deleteStack(&temp_sorted);  
                        fclose(file); 
                        return 0;
                    }
                }
                else{
                    if (!push(&temp_sorted, val)){
                        deleteStack(&temp_original);
                        deleteStack(&temp_sorted);
                        fclose(file);
                        return 0;
                    }
                }
            }
            val = 0;
            sign = 1;
            last_digit = 0;
            continue;
        }

        if (ch == '-'){
            sign = -1;
            continue;
        }

        if (ch < '0' || ch > '9'){
            deleteStack(&temp_original);
            deleteStack(&temp_sorted);
            fclose(file);
            return 0;
        }

        ch = ch - '0';
        val = val * 10 + ch;
        last_digit = 1;
    }

    if (last_digit == 1){
        if (flag == 1){
            val *= sign;
            if (!push(&temp_sorted, val)){
                deleteStack(&temp_sorted);
                deleteStack(&temp_original);
                fclose(file);
                return 0;
            }
        }
        else{
            val *= sign;
            if (!push(&temp_original, val)){
                deleteStack(&temp_sorted);
                deleteStack(&temp_original);
                fclose(file);
                return 0;
            }
        }   
    }

    if (fclose(file) == EOF){
        deleteStack(&temp_original);
        deleteStack(&temp_sorted);
        return 0;
    }

    int val1;
    int val2;
    while (!isEmpty(&temp_original)){
        pop(&temp_original, &val1);
        if (!push(original, val1)){
            deleteStack(&temp_sorted);
            deleteStack(&temp_original);
            return 0;
        }

        pop(&temp_sorted, &val2);
        if (!push(sorted, val2)){
            deleteStack(&temp_sorted);
            deleteStack(&temp_original);
            return 0;
        }
    }

    return 1;
}

int file_write_results(const char *filename, Stack * original){
    FILE *file = fopen(filename, "w");
    if (file == NULL){
        return 0;
    }

    Stack temp_original;
    temp_original.head = NULL;

    Stack temp_original2;
    temp_original2.head = NULL;

    int val1; 

    while (!isEmpty(original)){
        pop(original, &val1);

        if (!push(&temp_original, val1) || !push(&temp_original2, val1)){
            fclose(file);
            deleteStack(&temp_original);
            deleteStack(&temp_original2);
            return 0;
        }
    }

    while (!isEmpty(&temp_original2)){
        pop(&temp_original2, &val1);


        if (!push(original, val1)){
            fclose(file);
            deleteStack(&temp_original);

            deleteStack(&temp_original2);

            return 0;
        }
    }

    while (!isEmpty(&temp_original)){
        pop(&temp_original, &val1);
        if (fprintf(file, "%d ", val1) < 0){
            fclose(file);
            deleteStack(&temp_original);

            return 0;
        }
    }

    if (fprintf(file, "\n! ") < 0){
        fclose(file);
        deleteStack(&temp_original);

        return 0;
    }

    if (fclose(file) == EOF){
        return 0;
    }

    return 1;
}

int file_append_results(const char * filename, Stack *sorted){
    if (sorted == NULL){
        return 0;
    }

    FILE *file = fopen(filename, "a");
    Stack temp_sorted;
    temp_sorted.head = NULL;

    Stack copy;
    copy.head = NULL;

    int val;

    if (file == NULL){
        return 0;
    }

    while (!isEmpty(sorted)){
        pop(sorted, &val);
        if (!push(&temp_sorted, val)){
            fclose(file);
            deleteStack(&temp_sorted);
            return 0;
        }
    }


    while (!isEmpty(&temp_sorted)){
        pop(&temp_sorted, &val);
        if (!push(sorted, val) || !push(&copy, val)){
            fclose(file);
            deleteStack(&temp_sorted);
            deleteStack(&copy);
            return 0;
        }
    }

    while (!isEmpty(&copy)){
        pop(&copy, &val);
        if (fprintf(file, "%d ", val) < 0){
            fclose(file);
            deleteStack(&temp_sorted);
            deleteStack(&copy);
            return 0;
        }
    }


    if (fclose(file) == EOF){
        return 0;
    }
    return 1;
}