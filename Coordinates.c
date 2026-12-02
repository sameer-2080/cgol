#include "Coordinates.h"

Coordinates toLogical(Coordinates p)
{
  if(p.x < 0) p.x = 0;
  if(p.y < 0) p.y = 0;
  
  if(p.x >= W) p.x = W-1;
  if(p.y >= H) p.y = H-1;
  Coordinates logical = {p.x/box_size,p.y/box_size};
  if(logical.x >= W_logical) logical.x = W_logical-1;
  if(logical.y >= H_logical) logical.y = H_logical-1;

  return logical;
}

void toDrawable(Coordinates* p)
{
  if(p->x < 0) p->x = 0;
  if(p->y < 0) p->y = 0;

  if(p->x >= W_logical) p->x = W_logical-1;
  if(p->y >= H_logical) p->y = H_logical-1;

  p->x = padding+(p->x*box_size);
  p->y = padding+(p->y*box_size);
}