#ifndef STACK_H
#define STACK_H
#include <stdint.h>
#include "Coordinates.h"
#include "Constants.h"
typedef struct{
    Coordinates* cell_arr;
    int64_t size;
    int64_t cap;
    int32_t top;
}Stack;

void init(Stack* s, int64_t capacity);
void push(Stack* s, Coordinates* cell);
Coordinates* pop(Stack* s);

#endif