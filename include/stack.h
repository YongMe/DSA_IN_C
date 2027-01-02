/*
 *init sets up an empty stack.
- push adds an item on top.
- pop removes the top item and returns it.
- peek (or top) reads the top item without removing it.
- isEmpty checks whether there's nothing to pop.
- isFull checks whether there's no space left (for array-based stacks).
- size tells how many items are in it.
- display prints the items, usually from top to bottom.
 *
 * */

# ifndef  STACK_H
# define  STACK_H

typedef struct Stack Stack;


typedef enum{
    TYPE_INT,
    TYPE_FLOAT,
    TYPE_STRING,
    TYPE_BOOLEAN,
    TYPE_CHAR
} DataTypes;

typedef struct {
    DataTypes type;
    union{
        int i;
        float f;
        char *s;
        int b;
        char c;
    } value;
}Element;

Stack* stack_init(int size);

void stack_push(Stack *s, const Element *element);

Element* stack_pop(Stack *s);

const Element* stack_peek(const Stack *s);

int stack_isEmpty(const Stack *s);

int stack_isFull(const Stack *s);

int stack_size(const Stack *s);

void stack_display(const Stack *s);

void stack_clear(Stack *s);

void stack_free(Stack **s);

void element_display(const Element *e);

void element_free(Element **e);

# endif
