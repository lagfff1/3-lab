#include <stdio.h>
#include "stack.h"
#include "merge_sort.h"
#include "direct_insertion_sort.h"
#include <string.h>
#include "file.h"
#include <limits.h>
#include <time.h>


int main(int argc,char * argv[]){
    if (argc == 3){
        if (strcmp(argv[1], "--file") == 0){
            Stack original;
            Stack sorted;
            original.head = NULL;
            sorted.head = NULL;
            int val;

            if (!file_read_results(argv[2], &original, &sorted)){
                printf("файл не удалось прочитать\n");
            }

            else{
                while (!isEmpty(&original)){
                    pop(&original, &val);
                    printf("%d ", val);
                }

                printf("\n");

                while (!isEmpty(&sorted)){
                    pop(&sorted, &val);
                    printf("%d ", val);
                }
                printf("\n");
            }
        }

        else{
            printf("неправильный ввод\n");
            return 0;
        }
    }

    else if(argc != 1){
        printf("неправильный ввод\n");
        return 0;
    }

    while (1){
        printf("\n\n");
        printf("введите последовательность:");

        int ch1 = fgetc(stdin);
        int ch2;
        Stack stack;
        stack.head = NULL;
        int val = 0;
        int sign = 1;

        if (ch1 == '-'){
            sign = -1;
        }

        if (ch1 >= '0' && ch1 <= '9'){
            val = ch1 - '0';
        }

        else if ((ch1 < '0' || ch1 > '9') && ch1 != ' ' ){
            int answerResult;
            int endChoice;
            char endCheck;
            scanf("%*[^\n]");
            getchar();
            printf("ошибка ввода, попробуeте заново?\n");
            printf("введите 1 чтобы закончить выолнение программы или любой другой символ для выполнения программы:");
            answerResult = scanf("%d%c", &endChoice, &endCheck);

            if (answerResult == EOF) {
                printf("EOF");
                return 0;
            }

            if (answerResult == 2 && endChoice == 1 && endCheck == '\n') {
                return 0;
            }

            if (answerResult != 2 || endCheck != '\n' || endChoice != 1){
                if (endCheck != '\n'){
                    scanf("%*[^\n]");
                    getchar();
                }
                continue;
            }
        }

        int continue_program = 0;
        int push_last = 0;

        while ((ch2 = fgetc(stdin)) != '\n' && ch2 != EOF){

            if (((ch2 < '0' || ch2 > '9') && ch2 != ' ' && ch2 != '-') || (ch1 == '-' && ch2 == '-') || (ch1 == '-' && ch2 == ' ') || (ch1 <= '9' && ch1 >= '0' && ch2 == '-' )){
                int answerResult;
                int endChoice;
                char endCheck;
                scanf("%*[^\n]");
                getchar();
                printf("ошибка ввода, попробуeте заново?\n");
                printf("введите 1 чтобы закончить выолнение программы или любой другой символ для выполнения программы:");
                answerResult = scanf("%d%c", &endChoice, &endCheck);

                if (answerResult == EOF) {
                    printf("EOF");
                    return 0;
                }

                if (answerResult == 2 && endChoice == 1 && endCheck == '\n') {
                    return 0;
                }

                if (answerResult != 2 || endCheck != '\n' || endChoice != 1) {
                    if (endCheck != '\n'){
                        scanf("%*[^\n]");
                        getchar();
                    }

                    continue_program = 1;
                    push_last = 0;
                    break;
                }
            }
            
            if (ch1 == ' ' && ch2 == ' '){
                ch1 = ch2;
                continue;
            }

            if (ch1 == ' ' && ch2 == '-'){
                sign = -1;
            }

            if (ch1 >= '0' && ch1 <= '9' && ch2 == ' '){
                val *= sign;
                push(&stack, val);
                val = 0;
                sign = 1;
                ch1 = ch2;
                push_last = 0;
                continue;
            }


            if (ch2 >= '0' && ch2 <= '9'){

                int digit = ch2 - '0';
                if (val > (INT_MAX - digit) / 10){
                    printf("ошибка переполнения\n");
                    printf("введите 1 чтобы закончить выолнение программы или любой другой символ для выполнения программы:");
                    int answerResult;
                    int endChoice;
                    char endCheck;
                    answerResult = scanf("%d%c", &endChoice, &endCheck);

                    if (answerResult == EOF) {
                        printf("EOF");
                        return 0;
                    }

                    if (answerResult == 2 && endChoice == 1 && endCheck == '\n') {
                        return 0;
                    }

                    if (answerResult != 2 || endCheck != '\n' || endChoice != 1) {
                        if (endCheck != '\n'){
                            scanf("%*[^\n]");
                            getchar();
                        }

                        continue_program = 1;
                        push_last = 0;
                        break;
                    }
                }
                val = 10 * val + ch2 - '0';
                push_last = 1;
            }

            if (ch1 == ' ' && ch2 == '-'){
                sign = -1;
            }

            ch1 = ch2;
        }

        if (push_last == 1){    
            val *= sign;
            push(&stack, val);
        }

        if (continue_program == 1){
            continue;
        }

        if (!file_write_results("test.txt", &stack)){
            printf("произошла ошибка при вводе последовательности в файл\n");
        }

        Stack temp;
        temp.head = NULL;

        Stack copy;
        copy.head = NULL;

        while(!isEmpty(&stack)){
            pop(&stack, &val);
            push(&temp, val);
        }

        while (!isEmpty(&temp)){
            pop(&temp, &val);
            push(&stack, val);
            push(&copy, val);
        }
        clock_t start_direct = clock();
        direct_insertion_sort(&copy);
        clock_t end_direct = clock();

        double time_direct_insertion = (double)(end_direct - start_direct) / CLOCKS_PER_SEC;

        if (!file_append_results("test.txt", &copy)){
            printf("произошла ошибка при вводе последовательности в файл\n");
        }
        deleteStack(&copy);

        if (!file_read_results("test.txt", &temp, &copy)){
            printf("файл не удалось прочитать\n");
        }

        else{
            while (!isEmpty(&temp)){
                pop(&temp, &val);
                printf("%d ", val);
            }

            printf("\n");

            while (!isEmpty(&copy)){
                pop(&copy, &val);
                printf("%d ", val);
            }
            printf("\n");
        }

        clock_t start_merge = clock();
        Stack merge = merge_sort(&stack);
        clock_t end_merge = clock();
        double time_merge = (double)(end_merge - start_merge) / CLOCKS_PER_SEC;

        while(!isEmpty(&merge)){
            pop(&merge, &val);
            printf("%d ", val);
        }

        printf("\n");

        printf("время выполнения сортировки прямым включением = %.5lf\n", time_direct_insertion);
        printf("время выполнения сортировки слиянием = %.5lf\n", time_merge);

        printf("введите 1 чтобы закончить выолнение программы или любой другой символ для выполнения программы:");
        int answerResult;
        int endChoice;
        char endCheck;
        answerResult = scanf("%d%c", &endChoice, &endCheck);

        if (answerResult == EOF) {
            printf("EOF");
            return 0;
        }

        if (answerResult == 2 && endChoice == 1 && endCheck == '\n') {
            return 0;
        }

        if (answerResult != 2 || endCheck != '\n' || endChoice != 1) {
            if (endCheck != '\n'){
                scanf("%*[^\n]");
                getchar();
            }
        }
    }
}