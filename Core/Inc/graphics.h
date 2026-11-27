#ifndef GRAPHICS_H
#define GRAPHICS_H

#include "ST7789.h"
#include "font.h"
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define PI 3.14159265358979323846

enum orientation {
  ROTATE_NONE = 0,
  ROTATE_90 = 90,
  ROTATE_180 = 180,
  ROTATE_270 = 270
};

struct rectangle {
  uint16_t x;
  uint16_t y;
  uint16_t width;
  uint16_t height;
  uint16_t color;
  bool filled;
};

void fillRectangle(const struct ST7789 *screen, struct rectangle *rectangle,
                   uint16_t color);

void writeString(const struct ST7789 *screen, const uint8_t *str,
                 const struct font *font, uint16_t x, uint16_t y,
                 uint16_t color);

void writeChar(const struct ST7789 *screen, uint8_t c, const struct font *font,
               uint16_t x, uint16_t y, uint16_t color);

struct rectangle drawRectangle(const struct ST7789 *screen, uint16_t x,
                               uint16_t y, uint16_t width, uint16_t height,
                               bool filled, uint16_t color);

void drawBitmap(const struct ST7789 *screen, uint16_t x, uint16_t y,
                uint16_t width, uint16_t height, const uint16_t *pixels);

void drawHorizontalLine(const struct ST7789 *screen, uint16_t x, uint16_t y,
                        uint16_t length, uint16_t color);

void drawVerticalLine(const struct ST7789 *screen, uint16_t x, uint16_t y,
                      uint16_t length, uint16_t color);

void setBackgroundColor(const struct ST7789 *screen, uint16_t backgroundColor);

void drawBar(const struct ST7789 *screen, uint16_t x, uint16_t y,
             uint16_t length, uint16_t height, uint16_t color);

void drawHalfCircle(const struct ST7789 *screen, uint16_t x, uint16_t y,
                    uint16_t r, uint16_t color, enum orientation orient);

extern uint16_t currentBackgroundColor;
#endif // !GRAPHICS_H
