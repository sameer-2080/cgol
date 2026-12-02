#include "stack.h"
#include "Coordinates.h"
#include <stdlib.h>

void init(Stack* s, int64_t capacity){
    s->cap = capacity;
    s->cell_arr = calloc(capacity,sizeof(Coordinates));
    s->top = -1;
    s->size = s->cap-s->top;
}

void push(Stack* s, Coordinates* cell){
    if(s->top >= s->cap - 1){
        return;
    }
    s->top+=1;
    s->cell_arr[s->top] = *cell;
    s->size = s->cap-s->top;
}

Coordinates* pop(Stack* s){
    if(s->top<=-1) return NULL;
    Coordinates* element = &s->cell_arr[s->top];
    s->top-=1;
    s->size = s->cap-s->top;
    return element;
}