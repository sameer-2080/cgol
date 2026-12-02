#ifndef GRAPHICS_H
#define GRAPHICS_H
# include "Constants.h"

#define FENSTER_HEADER
# include "fenster.h"
# include "Coordinates.h"

void wait_for_vsync(int64_t* now, const int64_t time);
void drawBorder(struct fenster* f, bool paused);
void drawSquare(struct fenster* f, Coordinates* p, uint32_t color);
void updateFrame(struct fenster* frame, const uint8_t* cells);

#endif