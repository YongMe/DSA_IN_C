/**
- init, initializes the queue
- enqueue, adds element to the queue
- dequeue, removes element from the queue
- isEmpty, checks if the queue is empty
- isFull, checks if the queue is full
- size, returns the distance between front and rear
- display, prints the whole queue
*/

# ifndef QUEUE_H
# define QUEUE_H
# include <stddef.h>
# include <stdbool.h>

typedef struct Queue Queue;

typedef enum{
    TYPE_INT,
    TYPE_FLOAT,
    TYPE_STRING,
    TYPE_BOOLEAN,
    TYPE_CHAR
} DataTypes;

typedef struct{
    DataTypes type;
    
    union{
        int i;
        float f;
        char *s;
        bool b;
        char c;
    }value;

} Element;

Queue* queue_init(size_t capacity);

bool queue_enqueue_front(Queue *queue, const Element *e);

bool queue_enqueue_rear(Queue *queue, const Element *e);

Element* queue_dequeue_front(Queue *queue);

Element* queue_dequeue_rear(Queue *queue);

const Element* queue_peek_front(const Queue *queue);

const Element* queue_peek_rear(const Queue *queue);

bool queue_isEmpty(const Queue *queue);

bool queue_isFull(const Queue *queue);

size_t queue_size(const Queue *queue);

void queue_clear(Queue *queue);

void element_display(const Element *element);

void element_free(Element **element);

void queue_free(Queue **queue);

# endif
