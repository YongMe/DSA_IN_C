# include "../include/stack.h"
# include <stdio.h>
# include <stdlib.h>
# include <assert.h>
# include <string.h>
# include <strings.h>

// we have to use pointer to pointer becasue a single pointer could change the value of the address, not the address itself
// a function copies the pointer 
int validateAndSplit(char *input, char **data_type, char **data){
    if (input == NULL || data_type == NULL || data == NULL)
        return 0;
    input[strcspn(input, "\n")] = '\0';
    *data_type = strtok(input, " ");
    *data = strtok(NULL, "");

    if (*data_type != NULL && *data != NULL)
        return 1;
    return 0;
}


int main(void){

    int n;
    printf("--------------Stack test program ----------------\n\n\n");
    printf("Enter the no. of elements you want the stack to have: ");
    if (scanf("%d", &n) != 1){
        fprintf(stderr, "Error: not a number!!");
        return 1;
    }
    // throw away new line by scanf
    int c;
    while((c = getchar()) != '\n' && c != EOF);

    Stack *stack = stack_init(n);

    printf("\nData types:\n");
    printf("Integer -> TYPE_INT\n");
    printf("Float -> TYPE_FLOAT\n");
    printf("String -> TYPE_STRING\n");
    printf("Boolean -> TYPE_BOOLEAN\n");
    printf("Character -> TYPE_CHAR\n");
    
    printf("\nEnter each element along with their type: in format DATA_TYPE Value\n");
    for(int i = 0; i < n; i++){
        char input[60];
                if(fgets(input, sizeof(input), stdin) == NULL){
                    i--;
                    continue;
                };

        // these pointers dont need memory as they point to the part of the input using strtok
        char *data_type;
        char *data;

        if(!validateAndSplit(input, &data_type, &data)){
            fprintf(stderr, "Error: Wrong input try again!!\n");
            i--;
            continue;
        }
        Element e;
        
        if(strcasecmp(data_type, "INT") == 0){
            e.type = TYPE_INT;
            e.value.i = (int)strtol(data, NULL, 10);
        }
        else if(strcasecmp(data_type, "FLOAT") == 0){
            e.type = TYPE_FLOAT;
            e.value.f = strtof(data, NULL);
        }
        else if(strcasecmp(data_type, "STRING") == 0){
            e.type = TYPE_STRING;
            e.value.s =  data; // stack_push handles the copy we just pass the pointer
        }
        else if(strcasecmp(data_type, "BOOLEAN") == 0){
            e.type = TYPE_BOOLEAN;
            e.value.b = (int)strtol(data, NULL, 10);
        }
        else if(strcasecmp(data_type, "CHAR") == 0){
            e.type = TYPE_CHAR;
            e.value.c = data[0];
        }
        else{
            printf("Error: Wrong Input!! Try again\n");
            i--;
            continue;
        }
        stack_push(stack, &e);

    }
    stack_display(stack);
    if (stack_isFull(stack))
        printf("Stack is full\n");
    else
        printf("Stack is not full\n");

    element_display(stack_pop(stack));
    if (stack_isFull(stack))
        printf("Stack is full\n");
    else
        printf("Stack is not full\n");

    if (stack_isEmpty(stack))
        printf("Stack is empty\n");
    else
        printf("stack is not empty\n");
    printf("Popped element:\n");
    element_display(stack_pop(stack));
    element_display(stack_pop(stack));
    element_display(stack_pop(stack));
    element_display(stack_pop(stack));
    stack_display(stack);
    
    if (stack_isEmpty(stack))
        printf("Stack is empty\n");
    else
        printf("stack is not empty\n");

    stack_free(&stack);

    return 0;
}


