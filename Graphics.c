#include "fenster.h"
#include <stdint.h>
#include "Graphics.h"


void wait_for_vsync(int64_t* now, const int64_t time)
{
    if (time - *now < 1000 / hz) {
        fenster_sleep(1000 / hz - (time - *now));
    }
    *now = fenster_time();
}

void drawBorder(struct fenster* f, bool paused)
{
  for(int64_t i=0; i<W;i+=1)
  {
    for(int64_t j=0; j<H;j+=1)
    {
      if((i % box_size) < padding || (j % box_size) < padding) continue;
      fenster_pixel(f, i, j) = border_colors[paused];
    }
  }
}
void drawSquare(struct fenster* f, Coordinates* p, uint32_t color)
{
  p->x=(p->x>=W)? (W-1) : p->x;
  p->x=(p->x<0)? padding : p->x;
  p->y=(p->y>=H)? (H-1) : p->y;
  p->y=(p->y<0)? padding : p->y;

  int x_end = (p->x+box_size)-2*padding, y_end = (p->y+box_size)-2*padding;

  if (x_end>=W)
  {
    x_end=W-1;
    p->x = x_end-box_size;

  }
  if (y_end>=H)
  {
    y_end=H-1;
    p->y = y_end-box_size;

  }


  for(int64_t i=p->x ; i<=x_end ; i+=1)
  {
    for(int64_t j=p->y ; j<=y_end ; j+=1)
    {
      fenster_pixel(f, i, j) = color;
    }
  }
}

void updateFrame(struct fenster* frame, const uint8_t* cells)
{
    for(uint16_t j=0; j<H_logical; j+=1)
    {
      for(uint16_t i=0; i<W_logical; i+=1)
      {
        if(cells[j*W_logical+i])
        {
          Coordinates q={i,j};
          toDrawable(&q);
          drawSquare(frame, &q, colors[cells[j*W_logical+i]]);
        }
      }
    }
}