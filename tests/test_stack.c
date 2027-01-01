# include "../include/stack.h"
# include <assert.h>
# include <stdio.h>
// # define NDEBUG

 void main(void){
    Stack *s = stack_init(5);
    assert(s != NULL);
    printf("Stack ready to go\n");
    assert(stack_isEmpty(s));
    printf("Stack is empty!!\n");
    assert(stack_size(s) == 0);
    printf("Stack size is zero!!\n");
    stack_free(&s);
    assert(s == NULL);
    printf("Stack freed\n");
}
