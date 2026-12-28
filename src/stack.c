# include "../include/stack.h"
# include <stdlib.h>
# include <stdio.h>
# include <string.h>

# define malloc_check(x, ret) if(x == NULL){ \
    fprintf(stderr, "Memory allocation failed!!\n"); \
    free(x); \
    return ret; \
} 



struct Stack{
    Element *elements;
    int top;
    int size;
};

Stack* stack_init(int size){

    if(size <= 0){
        printf("Invalid size\n");
        return NULL;
    }

    Stack *stack = malloc(sizeof(Stack));
    malloc_check(stack, NULL);
    stack -> elements = malloc(size * sizeof(Element));
    malloc_check(stack -> elements, NULL);
    stack -> top = 0;
    stack -> size = size;

    return stack;
}

void stack_push(Stack *stack, Element *element){
    if(stack -> size < stack -> top){
        printf("Stack Overflow\n");
        return;
    }
    stack -> elements[stack -> top].type = element -> type;
    switch(element -> type){
        case TYPE_INT:
            stack -> elements[stack -> top].value.i = element -> value.i;
            break;
        case TYPE_FLOAT:
            stack -> elements[stack -> top].value.f = element -> value.f;
            break;
        case TYPE_STRING:
            stack -> elements[stack -> top].value.s = malloc(strlen(element -> value.s) + 1);
            malloc_check(stack -> elements[stack -> top].value.s, );
            strcpy(stack -> elements[stack -> top].value.s, element -> value.s);
            break;
        case TYPE_BOOLEAN:
            stack -> elements[stack -> top].value.b = element -> value.b;
            break;
        case TYPE_CHAR:
            stack -> elements[stack -> top].value.c = element -> value.c;

    }
    stack -> top++;
}
