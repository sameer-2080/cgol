#ifndef CONSTANTS_H
#define CONSTANTS_H
#include <stdint.h>
 
static int64_t vsync_now = 0;
static bool border = true;
constexpr uint8_t box_size = 20;
constexpr uint8_t padding = 1;
constexpr uint32_t colors[] = {0x000000,0xFFFFFF};
constexpr uint32_t border_colors[]={0x575757,0x2F4A63};
constexpr uint16_t W = 801;
constexpr uint16_t W_logical = (W-1)/box_size;
constexpr uint16_t H = 601;
constexpr uint16_t H_logical = (H-1)/box_size;
constexpr bool vsync = true;
constexpr uint8_t hz = 100;

static inline void toggle(uint8_t* num)
{
  *num = !*num;
}

#endif