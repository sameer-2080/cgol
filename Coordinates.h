#ifndef COORDINATES_H
#define COORDINATES_H
# include "Constants.h"
typedef struct
{
  int32_t x;
  int32_t y;
} Coordinates;

Coordinates toLogical(Coordinates p);
void toDrawable(Coordinates* p);

#endif