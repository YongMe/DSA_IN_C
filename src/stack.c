# include "../include/stack.h"
#include <stddef.h>
# include <stdlib.h>
# include <stdio.h>
# include <string.h>

# define malloc_check(x, ret) do {\ 
    if(x == NULL){\
        fprintf(stderr, "Error: Memory allocation failed!!\n");\
        return ret;\
    }\
}while(0)

# define null_check(x, ret) do { \
    if (x == NULL){ \
        fprintf(stderr, "Error: Invalid argument!!\n"); \
        return ret; \
    } \
}while(0)


struct Stack{
    Element *elements;
    int top;
    int capacity;
};

/**

@brief Initializes a new stack with a given capacity.
@param size Maximum number of elements the stack can hold.
@return Pointer to the newly created Stack on success.
    Returns NULL if the size is invalid or memory allocation fails.

@logic
- Checks whether the requested size is positive.
- Dynamically allocates memory for the Stack structure.
- Dynamically allocates an array of Elements based on the requested size.
- If allocating the element array fails, frees the previously
    allocated Stack structure to prevent a memory leak.
- Initializes top to -1, indicating that the stack is empty.
- Stores the maximum capacity and returns the stack pointer.

@note
- The stack uses top = -1 to represent an empty stack.
- The first element is inserted at index 0. */


Stack* stack_init(int size){

    if(size <= 0){
        printf("Invalid size\n");
        return NULL;
    }

    Stack *stack = malloc(sizeof(Stack));
    malloc_check(stack, NULL);
    stack -> elements = malloc(size * sizeof(Element));
    
    // couldn't use malloc check because we had to free stack
    if(stack -> elements == NULL){
        free(stack);
        fprintf(stderr, "Error: Memory allocation failed\n");
        return NULL;
    }

    stack -> top = -1;
    stack -> capacity = size;

    return stack;
}

/**

@brief Pushes an element onto the top of the stack.
@param stack Pointer to the stack.
@param element Pointer to the element that needs to be inserted.
@return void
@logic

- Checks whether the stack and element pointers are NULL.
- Checks whether the stack is full to prevent stack overflow.
- Calculates the next available index using top + 1.
- Copies the element's type and corresponding value into the stack.
- Uses a switch statement to handle different data types.
- For strings, dynamically allocates separate memory and performs
    a deep copy using strcpy().
- For primitive data types, directly copies the corresponding value.
- Increments top only after the insertion is successful.

@note
- Deep copying strings ensures that the stack owns its own copy
    instead of sharing the original string's memory.
- The original element remains unchanged.

@warning
- If memory allocation for a string fails, the element is not pushed
    and top remains unchanged. */


void stack_push(Stack *stack, const Element *element){

    null_check(stack, );
    null_check(element, );

    if(stack_isFull(stack)){
        fprintf(stderr, "Error: Stack Overflow\n");
        return;
    }
    int index = stack -> top + 1;
    stack -> elements[index].type = element -> type;
    switch(element -> type){

        case TYPE_INT:
            stack -> elements[index].value.i = element -> value.i;
            break;
        case TYPE_FLOAT:
            stack -> elements[index].value.f = element -> value.f;
            break;
        case TYPE_STRING:
            null_check(element -> value.s, );
            stack -> elements[index].value.s = malloc(strlen(element -> value.s) + 1);
            malloc_check(stack -> elements[index].value.s, );
            strcpy(stack -> elements[index].value.s, element -> value.s);
            break;
        case TYPE_BOOLEAN:
            stack -> elements[index].value.b = element -> value.b;
            break;
        case TYPE_CHAR:
            stack -> elements[index].value.c = element -> value.c;
            break;
        default:
            fprintf(stderr, "Error: Invalid input\n");
            return;

    }
    stack -> top++;
}

/**

@brief Removes and returns the top element of the stack.
@param stack Pointer to the stack.
@return Pointer to a dynamically allocated copy of the popped element.
- Returns NULL if the stack is empty, the stack pointer is NULL,
    or memory allocation fails.

@logic
- Checks whether the stack pointer is NULL.
- Checks whether the stack is empty to prevent stack underflow.
- Dynamically allocates memory for a new Element structure.
- Copies the type of the top element.
- If the element is a string:
- Allocates separate memory for the string.
- Copies the original string into the newly allocated memory.
- Frees the original string stored inside the stack.
- For primitive data types, directly copies the union value.
- Decrements top to remove the element logically from the stack.
- Returns the dynamically allocated copy.

@note
A deep copy is performed for strings because simply copying the
string pointer would cause both elements to share the same memory.

@warning
The returned Element is dynamically allocated.
The caller is responsible for freeing it.
If the returned element contains a string, the caller must free
both the string and the Element structure. */

Element* stack_pop(Stack *stack){

    null_check(stack, NULL);

    if(stack_isEmpty(stack)){
        fprintf(stderr, "Error: Stack Underflow!!\n");
        return NULL;
    }

    //creating a copy
    Element *copy = malloc(sizeof(Element));
    malloc_check(copy, NULL);
    copy -> type = stack -> elements[stack -> top].type;
    
    if(copy -> type == TYPE_STRING){
        copy -> value.s = malloc(strlen(stack -> elements[stack -> top].value.s) + 1);

        // couldn't use malloc check because we had to free copy
        if(copy -> value.s == NULL){
            free(copy);
            fprintf(stderr, "Error: memory allocation failed!!\n");
            return NULL;
        }

        strcpy(copy -> value.s, stack -> elements[stack -> top].value.s);
    }
    else
        copy -> value = stack -> elements[stack -> top].value;

    if(stack -> elements[stack -> top].type == TYPE_STRING)
        free(stack -> elements[stack -> top].value.s);

    stack -> top--;
    return copy;
}

/**

@brief Checks whether the stack is empty.
@param stack Pointer to the stack.
@return 1 if the stack is empty.
- 0 if the stack contains at least one element.
- 1 if the stack pointer is NULL.

@logic
- Checks whether the stack pointer is NULL.
- Compares top with -1.
- If top == -1, the stack contains no elements.

@note
- The stack uses -1 as the initial value of top to represent
    an empty stack. */

int stack_isEmpty(const Stack *stack){
    null_check(stack, 1);
    return stack -> top == -1;
}

/**

@brief Checks whether the stack has reached its maximum capacity.
@param stack Pointer to the stack.
@return 1 if the stack is full.
- 0 if the stack has available space.
- 1 if the stack pointer is NULL.

@logic
- Checks whether the stack pointer is NULL.
- Compares top with capacity - 1.
- If both are equal, the stack is full.

@note
- Since array indexing starts at 0, the last valid index is
capacity - 1. */

int stack_isFull(const Stack *stack){
    null_check(stack, 1);
    return stack -> top == stack -> capacity - 1;
}

/**

@brief Returns a pointer to the top element without removing it.
@param stack Pointer to the stack.
@return Pointer to the top element.
- Returns NULL if the stack is empty or the stack pointer is NULL.

@logic
- Checks whether the stack pointer is NULL.
- Checks whether the stack is empty.
- If the stack contains elements, returns the address of the
    element at index top.

@note
- Unlike stack_pop(), this function does not remove the element
    or allocate new memory.

@warning
The returned pointer refers to the stack's internal array.
The caller must not free this pointer. */

const Element* stack_peek(const Stack *stack){

    null_check(stack, NULL);

    if(stack_isEmpty(stack)){
        fprintf(stderr, "Error: No elements in stack!!\n");
        return NULL;
    }
    return &stack -> elements[stack -> top];
}

/**

@brief Returns the current number of elements in the stack.
@param stack Pointer to the stack.
@return Number of elements currently present in the stack.
- Returns -1 if the stack pointer is NULL.

@logic
- Checks whether the stack pointer is NULL.
- Calculates the number of elements using top + 1.

@note
- Since top represents the index of the last occupied position,
    adding 1 gives the total number of elements.
- For an empty stack, top = -1, so the size becomes 0. */

int stack_size(const Stack *stack){

    null_check(stack, -1);

    return stack -> top + 1;
}

/**

@brief Displays the type and value of a single element.
@param e Pointer to the element that needs to be displayed.
@return void
@logic
- Checks whether the element pointer is NULL.
- Uses a switch statement to identify the data type of the element.
- Prints the type and the corresponding value.
- Prints an error message if the type is not recognised.

@note
- This function only reads the element. It does not modify or free it.
- It is safe to use on popped, peeked and internal stack elements. */

Element* element_display(Element *e){
    null_check(e, NULL);

    DataTypes d = e -> type;
    switch(d){
        case TYPE_INT:
            printf("Type: Integer, Value: %d\n", e -> value.i);
            break;
        case TYPE_FLOAT:
            printf("Type: Float, Value: %f\n", e -> value.f);
            break;
            case TYPE_STRING:
            printf("Type: String, Value: %s\n", e -> value.s);
            break;
        case TYPE_BOOLEAN:
            printf("Type: Boolean, Value: %s\n", (e -> value.b != 0)? "true" : "false");
            break;
        case TYPE_CHAR:
            printf("Type: Character, Value: %c\n", e -> value.c);
            break;
        default:
            fprintf(stderr, "Error: Invalid input\n");

    }
    return e;
}

/**

@brief Displays the type and value of a single element.
@param e Pointer to the element that needs to be displayed.
@return void
@logic
- Checks whether the element pointer is NULL.
- Uses a switch statement to identify the data type of the element.
- Prints the type and the corresponding value.
- Prints an error message if the type is not recognised.

@note
- This function only reads the element. It does not modify or free it.
- It is safe to use on popped, peeked and internal stack elements. */


void element_free(Element **e){
    if(e == NULL || *e == NULL)
        return;
    
    if((**e).type == TYPE_STRING)
        free((**e).value.s);
    free(*e);
    *e = NULL;
}

/**

@brief Displays all elements currently present in the stack.
@param stack Pointer to the stack.
@return void
@logic
- Checks whether the stack pointer is NULL.
- Iterates through the stack starting from top and moving towards 0.
- Uses a switch statement to identify the data type of each element.
- Prints the corresponding value based on its type.

@note
- Elements are displayed from top to bottom, following the LIFO
    (Last In, First Out) principle.
- This function only reads the stack and does not modify its contents. */

void stack_display(const Stack *stack){

    null_check(stack, );

    printf("Elements in the stack: (top to bottom)\n\n");
    for(int i = stack -> top; i >= 0; i--){
        element_display(&stack -> elements[i]);
    }
}

/**

@brief Removes all elements from the stack without destroying the stack.
@param stack Pointer to the stack.
@return void
@logic
- Checks whether the stack pointer is NULL.
- Iterates through all currently occupied elements.
- Checks the type of each element.
- If an element contains a string, frees its dynamically allocated
    memory to prevent memory leaks.
- Sets freed string pointers to NULL to avoid dangling pointers
    in the unused array positions.
- Resets top to -1, marking the stack as empty.

@note
- The stack structure and its element array are NOT freed.
- This allows the stack to be reused after clearing.
@see stack_free() */

void stack_clear(Stack *stack){
    null_check(stack, );
    
    for(int i = 0; i <= stack -> top; i++){
        if(stack -> elements[i].type == TYPE_STRING){
            free(stack -> elements[i].value.s);
            stack->elements[i].value.s = NULL;
        }
    }
    stack -> top = -1;
}

/**

@brief Completely destroys the stack and releases all allocated memory.
@param stack Double pointer to the stack.
@return void
@logic
- Checks whether the double pointer or the stack itself is NULL.
- Iterates through all occupied elements.
- Frees the dynamically allocated memory of every string element.
- Frees the element array.
- Frees the Stack structure itself.
- Sets the caller's stack pointer to NULL.

@note
- A double pointer (Stack **) is used because passing a normal pointer
- would only allow the function to modify its local copy.
- By passing the address of the caller's pointer, the function can
    set the original pointer to NULL after freeing the stack.

@warning
- The stack must not be accessed after calling this function.
@see stack_clear() */

// had to use pointer to a pointer because if passed a single pointer the function
// makes a copy pointer pointing to the same address and can just change the address
// it cannot change the other pointer. So address of the pointer should be passed 
// while calling it like stack_free(&stack);
// stack_free frees every string inside elements, elements itself and the whole stack
//


void stack_free(Stack **stack){

    if(stack == NULL || *stack == NULL)
        return;

    for(int i = 0; i <= (*stack) -> top; i++){
        if((*stack) -> elements[i].type == TYPE_STRING){
            free((*stack) -> elements[i].value.s);
            (*stack) -> elements[i].value.s = NULL;
        }

    }
    free((*stack) -> elements);
    (*stack) -> elements = NULL;
    free(*stack);
    *stack = NULL;

    printf("Memory freed\n");
}



/*
 *
gcc -Wall -Wextra -Wpedantic -g \
-fsanitize=address,undefined \
stack.c main.c -o stack
 *
 *
 */
