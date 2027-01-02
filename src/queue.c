# include <stdlib.h>
# include <stdio.h>
# include <stdbool.h>
# include <string.h>
# include "../include/queue.h"
# define malloc_check(x, ret) do{\
    if(x == NULL){\
        fprintf(stderr, "Error: Memory allocation failed!!");\
        return ret;\
    }\
}while(0);
# define null_check(x, ret) do{\
    if(x == NULL){\
        fprintf(stderr, "Error: null pointer passed");\
        return ret;\
    }\
}while(0);


struct Queue{
    Element *elements;
    size_t capacity;
    int front;
    int rear;
};

Queue* queue_init(size_t capacity){
    
    if(capacity <= 0){
        fprintf(stderr, "Error: Capacity given is invalid");
    }

    Queue *queue = malloc(sizeof(Queue));
    queue -> elements = malloc(sizeof(Element) * capacity);
    queue -> front = queue -> rear = -1;
    queue -> capacity = capacity;

    return queue;
}

bool queue_enqueue_rear(Queue *queue, const Element *element){
    if(queue == NULL || element == NULL)
        return false;

    if(queue_isFull(queue)){
        fprintf(stderr, "Queue overflow!!!\n");
        return false;
    }

    DataTypes type = element -> type;
    int index = (queue -> rear + 1) % queue -> capacity;
    switch(type){
        case TYPE_INT:
            queue -> elements[index].value.i = element -> value.i;
            break;
        
        case TYPE_STRING:
            null_check(element -> value.s, false);
            queue -> elements[index].value.s = malloc(strlen(element -> value.s) + 1);
            malloc_check(queue -> elements[index].value.s, false);
            strcpy(queue -> elements[index].value.s, element -> value.s);
            break;
        
        case TYPE_FLOAT:
            queue -> elements[index].value.f = element -> value.f;
            break;
        
        case TYPE_BOOLEAN:
            queue -> elements[index].value.b = element -> value.b;
            break;

        case TYPE_CHAR:
            queue -> elements[index].value.c = element -> value.c;
            break;

        default:
            fprintf(stderr, "Error: Wrong Input!!!");
    }
    if(queue_isEmpty(queue))
        queue -> front = queue -> rear = 0;
    else
        queue -> rear = (queue -> rear + 1) % queue -> capacity;

    return true;

}

bool queue_enqueue_front(Queue *queue, const Element *element){
    if(queue == NULL || element == NULL)
        return false;
    if(queue_isFull(queue)){
        fprintf(stderr, "Error: Queue overflow!!!");
        return false;
    }
    int index;
    if(queue -> front == 0)
        index = queue -> capacity - 1;
    else if(queue_isEmpty(queue))
        index = 0;
    else
        index = queue -> front - 1;

    DataTypes type = element -> type;

    switch(type){
        case TYPE_INT:
            queue -> elements[index].value.i = element -> value.i;
            break;
        
        case TYPE_STRING:
            null_check(element -> value.s, false);
            queue -> elements[index].value.s = malloc(strlen(element -> value.s) + 1);
            malloc_check(queue -> elements[index].value.s, false);
            strcpy(queue -> elements[index].value.s, element -> value.s);
            break;
        
        case TYPE_FLOAT:
            queue -> elements[index].value.f = element -> value.f;
            break;
        
        case TYPE_BOOLEAN:
            queue -> elements[index].value.b = element -> value.b;
            break;

        case TYPE_CHAR:
            queue -> elements[index].value.c = element -> value.c;
            break;

        default:
            fprintf(stderr, "Error: Wrong Input!!!");
    }
    if(queue_isEmpty(queue))
        queue -> rear = queue -> front = 0;
    else
        queue -> front = index;

    return true;

}

Element* queue_dequeue_rear(Queue *queue){
    
    null_check(queue, NULL);
    
    if(queue_isEmpty(queue)){
        fprintf(stderr, "Queue underflow!!!");
        return NULL;
    }

    int index = queue -> rear;
    DataTypes type = queue -> elements[index].type;

    Element *copy = malloc(sizeof(Element));
    copy -> type = type;
    malloc_check(copy, NULL);
    if(type == TYPE_STRING){

        // couldn't use null check or malloc check in both cases because
        // we must free copy 
        if(queue -> elements[index].value.s == NULL){
            fprintf(stderr, "Error: String inside queue is NULL!!");
            free(copy);
            copy = NULL;
            return NULL;
        }

        copy -> value.s = malloc(strlen(queue -> elements[index].value.s) + 1);
        
        if(copy -> value.s == NULL){
            fprintf(stderr, "Error: Couldn't copy string!!!");
            free(copy);
            copy = NULL;
            return NULL;
        }

        strcpy(copy -> value.s, queue -> elements[index].value.s);
        free(queue -> elements[index].value.s);
        queue -> elements[index].value.s = NULL;
        
    }
    else {
        copy -> value =  queue -> elements[index].value;
    }

    if(queue -> rear == queue -> front)
        queue -> rear = queue -> front = -1;
    else if(queue -> rear == 0)
        queue -> rear = queue -> capacity - 1;
    else
        queue -> rear -= 1;

    return copy;

}
 Element* queue_dequeue_front(Queue *queue){
    
    null_check(queue, NULL);
    
    if(queue_isEmpty(queue)){
        fprintf(stderr, "Queue underflow!!!");
        return NULL;
    }

    int index = queue -> front;
    DataTypes type = queue -> elements[index].type;

    Element *copy = malloc(sizeof(Element));
    copy -> type = type;
    malloc_check(copy, NULL);
    if(type == TYPE_STRING){

        // couldn't use null check or malloc check in both cases because
        // we must free copy 
        if(queue -> elements[index].value.s == NULL){
            fprintf(stderr, "Error: String inside queue is NULL!!");
            free(copy);
            copy = NULL;
            return NULL;
        }

        copy -> value.s = malloc(strlen(queue -> elements[index].value.s) + 1);
        
        if(copy -> value.s == NULL){
            fprintf(stderr, "Error: Couldn't copy string!!!");
            free(copy);
            copy = NULL;
            return NULL;
        }

        strcpy(copy -> value.s, queue -> elements[index].value.s);
        free(queue -> elements[index].value.s);
        queue -> elements[index].value.s = NULL;
        
    }
    else {
        copy -> value =  queue -> elements[index].value;
    }

    if(queue -> rear == queue -> front)
        queue -> rear = queue -> front = -1;
    else if(queue -> front == 0)
        queue -> front = queue -> capacity - 1;
    else
        queue -> rear -= 1;

    return copy;

} 
 

const Element* queue_peek_front(const Queue *queue){
    null_check(queue, NULL);

    if(queue_isEmpty(queue)){
        fprintf(stderr, "Error: No elements in the queue!!!");
        return NULL;
    }

    return &queue -> elements[queue -> front];
}

const Element* queue_peek_rear(const Queue *queue){
    null_check(queue, NULL);

    if(queue_isEmpty(queue)){
        fprintf(stderr, "Error: No elements in the queue!!");
        return NULL;
    }

    return &queue -> elements[queue -> rear];
}


bool queue_isEmpty(const Queue *queue){
    null_check(queue, true);

    if(queue -> rear == -1 || queue -> front == -1)
        return true;

    if(queue -> rear < queue -> front)
        return true;


    return false;
}
  
  

  
  

  
  
  
  

  
  
  
  
  
  
  
  

  
  
  
  
  
  
  
  

  
  
  
  
  
  
  
  

  
  
  
  
  
  

  

}
