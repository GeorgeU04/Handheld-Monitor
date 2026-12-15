#include "graphics.h"
#include "SPI.h"
#include "ST7789.h"
#include <math.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

uint16_t currentBackgroundColor =
    ST7789_WHITE; // White is default background color

static void writeChar(const struct ST7789 *screen, uint8_t c,
                      const struct font *font, uint16_t x, uint16_t y,
                      uint16_t color) {
  setBoundCursor(screen, x, x + font->width - 1, y, y + font->height - 1);
  writeCommand(screen, ST7789_RAMWR);

  screen->CSPort->BSRR = (1 << screen->CSPin << 16);
  screen->DCPort->BSRR = (1 << screen->DCPin); // Set for data

  int8_t index = getCharIndex(c);
  if (index == -1) { // Treat any error as a space
    for (size_t i = 0; i < font->width * font->height; i++) {
      SPI1Transfer((uint8_t)(currentBackgroundColor >> 8)); // Send high byte
      SPI1Transfer((uint8_t)currentBackgroundColor);        // Send low byte
    }
  } else {
    for (size_t i = 0; i < font->height * font->bytesPerRow; i++) {
      for (size_t j = 0; j < font->width; j++) {
        if (j % 8 == 0 && j != 0)
          i++;
        if ((font->glyph[font->height * index * font->bytesPerRow + i] >>
             (7 - (j % 8))) &
            1U) {
          SPI1Transfer((uint8_t)(color >> 8)); // Send high byte
          SPI1Transfer((uint8_t)color);        // Send low byte
        } else {
          SPI1Transfer(
              (uint8_t)(currentBackgroundColor >> 8));   // Send high byte
          SPI1Transfer((uint8_t)currentBackgroundColor); // Send low byte
        }
      }
    }
  }
  screen->CSPort->BSRR = (1 << screen->CSPin);
};

static void writeString(const struct ST7789 *screen, const uint8_t *str,
                        const struct font *font, uint16_t x, uint16_t y,
                        uint16_t color) {
  while (*str) {
    writeChar(screen, *str++, font, x, y, color);
    x += font->width;
  }
}

struct text drawText(const struct ST7789 *screen, uint8_t *text,
                     const struct font *font, uint16_t x, uint16_t y,
                     uint16_t color) {
  struct text t = {.text = text, .font = font, .color = color, .x = x, .y = y};
  writeString(screen, text, font, x, y, color);
  return t;
}

void updateText(const struct ST7789 *screen, struct text *oldText,
                uint8_t *newText, uint16_t color) {
  writeString(screen, newText, oldText->font, oldText->x, oldText->y, color);
}

void setBackgroundColor(const struct ST7789 *screen, uint16_t backgroundColor) {
  currentBackgroundColor = backgroundColor;
  fillSolid(screen, backgroundColor);
}

void drawVerticalLine(const struct ST7789 *screen, uint16_t x, uint16_t y,
                      uint16_t length, uint16_t color) {
  setBoundCursor(screen, x, x, y, y + length - 1);
  writeCommand(screen, ST7789_RAMWR);
  screen->CSPort->BSRR = (1 << screen->CSPin << 16);
  screen->DCPort->BSRR = (1 << screen->DCPin); // Set for data
  for (size_t i = 0; i < length; i++) {
    SPI1Transfer((uint8_t)(color >> 8)); // Send high byte
    SPI1Transfer((uint8_t)color);        // Send low byte
  }
  screen->CSPort->BSRR = (1 << screen->CSPin);
}

void drawHorizontalLine(const struct ST7789 *screen, uint16_t x, uint16_t y,
                        uint16_t length, uint16_t color) {
  setBoundCursor(screen, x, x + length - 1, y, y);
  writeCommand(screen, ST7789_RAMWR);
  screen->CSPort->BSRR = (1 << screen->CSPin << 16);
  screen->DCPort->BSRR = (1 << screen->DCPin); // Set for data
  for (size_t i = 0; i < length; i++) {
    SPI1Transfer((uint8_t)(color >> 8)); // Send high byte
    SPI1Transfer((uint8_t)color);        // Send low byte
  }
  screen->CSPort->BSRR = (1 << screen->CSPin);
}

void drawHalfCircle(const struct ST7789 *screen, uint16_t x, uint16_t y,
                    uint16_t r, uint16_t color, enum orientation orient) {
  uint16_t tempX = 0;
  uint16_t tempY = 0;
  for (size_t i = orient; i < (size_t)orient + 180; i++) {
    tempX = r * cos(i * (PI / 180)) + x;
    tempY = r * sin(i * (PI / 180)) + y;
    setCursorPosition(screen, tempX, tempY);
    writeCommand(screen, ST7789_RAMWR);
    screen->CSPort->BSRR = (1 << screen->CSPin << 16);
    screen->DCPort->BSRR = (1 << screen->DCPin); // Set for data
    SPI1Transfer((uint8_t)(color >> 8));         // Send high byte
    SPI1Transfer((uint8_t)color);                // Send low byte
  }
  screen->CSPort->BSRR = (1 << screen->CSPin);
}

struct bar drawBar(const struct ST7789 *screen, uint16_t x, uint16_t y,
                   uint16_t width, uint16_t height, uint8_t percentFilled,
                   uint16_t fillColor, uint16_t color) {
  struct bar b = {.x = x,
                  .y = y,
                  .color = color,
                  .width = width,
                  .height = height,
                  .percentFilled = percentFilled,
                  .filleColor = fillColor};

  drawHorizontalLine(screen, x, y, width - 1, color);
  drawHorizontalLine(screen, x, y + height - 1, width - 1, color);
  drawHalfCircle(screen, x, y + height / 2, height / 2, color, ROTATE_90);
  drawHalfCircle(screen, x + width - 1, y + height / 2, height / 2, color,
                 ROTATE_270);
  screen->CSPort->BSRR = (1 << screen->CSPin);
  return b;
}

static void fillBarRect(const struct ST7789 *screen, uint16_t x0, uint16_t x1,
                        uint16_t y0, uint16_t y1, uint16_t color) {
  if (x0 > x1 || y0 > y1)
    return;

  setBoundCursor(screen, x0, x1, y0, y1);
  writeCommand(screen, ST7789_RAMWR);
  screen->CSPort->BSRR = (1 << screen->CSPin << 16);
  screen->DCPort->BSRR = (1 << screen->DCPin); // Set for data
  uint32_t pixels = (uint32_t)(x1 - x0 + 1) * (uint32_t)(y1 - y0 + 1);
  for (uint32_t i = 0; i < pixels; i++) {
    SPI1Transfer((uint8_t)(color >> 8)); // Send high byte
    SPI1Transfer((uint8_t)color);        // Send low byte
  }
  screen->CSPort->BSRR = (1 << screen->CSPin);
}

static void drawClippedSpan(const struct ST7789 *screen, int16_t x0, int16_t x1,
                            int16_t row, uint16_t color) {
  if (x1 < 0 || x0 >= (int16_t)ST7789_WIDTH || x0 > x1)
    return;
  if (x0 < 0)
    x0 = 0;
  if (x1 >= (int16_t)ST7789_WIDTH)
    x1 = (int16_t)ST7789_WIDTH - 1;
  if (x0 > x1)
    return;

  drawHorizontalLine(screen, (uint16_t)x0, (uint16_t)row,
                     (uint16_t)(x1 - x0 + 1), color);
}

static void fillHalfCircleSpans(const struct ST7789 *screen, int16_t centerX,
                                int16_t centerY, int16_t radius, int16_t yMin,
                                int16_t yMax, bool leftSide, int16_t cutoff,
                                uint16_t color, uint16_t emptyColor) {
  if (radius < 1)
    return;

  int16_t rowStart = centerY - radius;
  int16_t rowEnd = centerY + radius;
  if (rowStart < yMin)
    rowStart = yMin;
  if (rowEnd > yMax)
    rowEnd = yMax;

  for (int16_t row = rowStart; row <= rowEnd; row++) {
    if (row < 0 || row >= (int16_t)ST7789_HEIGHT)
      continue;

    int16_t dy = row - centerY;
    int32_t inside = (int32_t)radius * radius - (int32_t)dy * dy;
    if (inside < 0)
      continue;
    int16_t dx = (int16_t)(sqrt((double)inside) + 0.5);

    int16_t x0 = leftSide ? centerX - dx : centerX;
    int16_t x1 = leftSide ? centerX : centerX + dx;

    if (x0 <= cutoff) {
      int16_t filledEnd = x1 < cutoff ? x1 : cutoff;
      drawClippedSpan(screen, x0, filledEnd, row, color);
    }
    if (x1 > cutoff) {
      int16_t emptyStart =
          x0 > (int16_t)(cutoff + 1) ? x0 : (int16_t)(cutoff + 1);
      drawClippedSpan(screen, emptyStart, x1, row, emptyColor);
    }
  }
}

void fillBar(const struct ST7789 *screen, struct bar *bar,
             uint8_t percentFilled, uint16_t fillColor) {
  if (bar->height < 3 || bar->width == 0)
    return;
  if (percentFilled > 100)
    percentFilled = 100;

  bar->percentFilled = percentFilled;
  bar->filleColor = fillColor;

  int16_t centerY = (int16_t)bar->y + (int16_t)(bar->height / 2);
  int16_t radius = (int16_t)(bar->height / 2) - 1;
  int16_t yMin = (int16_t)bar->y + 1;
  int16_t yMax = (int16_t)bar->y + (int16_t)bar->height - 2;
  int16_t leftEdge = (int16_t)bar->x - radius;
  int16_t rightEdge = (int16_t)bar->x + (int16_t)bar->width - 1 + radius;
  uint16_t span = (uint16_t)(rightEdge - leftEdge + 1);
  uint16_t filled = (uint16_t)((uint32_t)span * percentFilled / 100);
  int16_t cutoff =
      filled == 0 ? (int16_t)(leftEdge - 1) : (int16_t)(leftEdge + filled - 1);

  fillHalfCircleSpans(screen, (int16_t)bar->x, centerY, radius, yMin, yMax,
                      true, cutoff, fillColor, currentBackgroundColor);

  int16_t rectRight = (int16_t)bar->x + (int16_t)bar->width - 1;
  if (cutoff >= (int16_t)bar->x) {
    int16_t fillEnd = cutoff < rectRight ? cutoff : rectRight;
    fillBarRect(screen, bar->x, (uint16_t)fillEnd, (uint16_t)yMin,
                (uint16_t)yMax, fillColor);
  }
  if (cutoff < rectRight) {
    int16_t emptyStart =
        cutoff + 1 > (int16_t)bar->x ? cutoff + 1 : (int16_t)bar->x;
    fillBarRect(screen, (uint16_t)emptyStart, (uint16_t)rectRight,
                (uint16_t)yMin, (uint16_t)yMax, currentBackgroundColor);
  }

  fillHalfCircleSpans(screen, (int16_t)bar->x + (int16_t)bar->width - 1,
                      centerY, radius, yMin, yMax, false, cutoff, fillColor,
                      currentBackgroundColor);
}

void drawBitmap(const struct ST7789 *screen, uint16_t x, uint16_t y,
                uint16_t width, uint16_t height, const uint16_t *pixels) {
  setBoundCursor(screen, x, x + width - 1, y, y + height - 1);
  writeCommand(screen, ST7789_RAMWR);
  screen->CSPort->BSRR = (1 << screen->CSPin << 16);
  screen->DCPort->BSRR = (1 << screen->DCPin); // Set for data
  for (size_t i = 0; i < width * height; i++) {
    SPI1Transfer((uint8_t)(pixels[i] >> 8)); // Send high byte
    SPI1Transfer((uint8_t)pixels[i]);        // Send low byte
  }
  screen->CSPort->BSRR = (1 << screen->CSPin);
}

struct rectangle drawRectangle(const struct ST7789 *screen, uint16_t x,
                               uint16_t y, uint16_t width, uint16_t height,
                               bool filled, uint16_t color) {
  struct rectangle rectangle = {
      .height = height, .color = color, .y = y, .x = x, .width = width};
  if (filled) {
    rectangle.filled = true;
    setBoundCursor(screen, x, x + width - 1, y, y + height - 1);
    writeCommand(screen, ST7789_RAMWR);
    screen->CSPort->BSRR = (1 << screen->CSPin << 16);
    screen->DCPort->BSRR = (1 << screen->DCPin); // Set for data
    for (size_t i = 0; i < height * width; i++) {
      SPI1Transfer((uint8_t)(color >> 8)); // Send high byte
      SPI1Transfer((uint8_t)color);        // Send low byte
    }
  } else {
    rectangle.filled = false;
    drawHorizontalLine(screen, x, y, width - 1, color);
    drawHorizontalLine(screen, x, y + height - 1, width - 1, color);
    drawVerticalLine(screen, x, y, height - 1, color);
    drawVerticalLine(screen, x + width - 1, y, height - 1, color);
  }
  screen->CSPort->BSRR = (1 << screen->CSPin);
  return rectangle;
}

void fillCircle(const struct ST7789 *screen, int16_t cx, int16_t cy,
                int16_t radius, uint16_t color) {
  if (radius < 0)
    return;

  for (int16_t row = (int16_t)(cy - radius); row <= (int16_t)(cy + radius);
       row++) {
    if (row < 0 || row >= (int16_t)ST7789_HEIGHT)
      continue;

    int16_t dy = (int16_t)(row - cy);
    int32_t inside = (int32_t)radius * radius - (int32_t)dy * dy;
    if (inside < 0)
      continue;

    int16_t dx = (int16_t)(sqrt((double)inside) + 0.5);
    int16_t x0 = (int16_t)(cx - dx);
    int16_t x1 = (int16_t)(cx + dx);
    if (x1 < 0 || x0 >= (int16_t)ST7789_WIDTH)
      continue;
    if (x0 < 0)
      x0 = 0;
    if (x1 >= (int16_t)ST7789_WIDTH)
      x1 = (int16_t)ST7789_WIDTH - 1;

    drawHorizontalLine(screen, (uint16_t)x0, (uint16_t)row,
                       (uint16_t)(x1 - x0 + 1), color);
  }
}

void fillRoundRect(const struct ST7789 *screen, uint16_t x, uint16_t y,
                   uint16_t width, uint16_t height, uint16_t color) {
  if (width == 0 || height < 2)
    return;

  uint16_t radius = height / 2;
  if (width <= height) {
    fillCircle(screen, (int16_t)(x + width / 2), (int16_t)(y + radius),
               (int16_t)radius, color);
    return;
  }

  drawRectangle(screen, (uint16_t)(x + radius), y,
                (uint16_t)(width - (2 * radius)), height, true, color);
  fillCircle(screen, (int16_t)(x + radius), (int16_t)(y + radius),
             (int16_t)radius, color);
  fillCircle(screen, (int16_t)(x + width - radius), (int16_t)(y + radius),
             (int16_t)radius, color);
}

void fillRectangle(const struct ST7789 *screen, struct rectangle *rectangle,
                   uint16_t color) {
  if (rectangle->filled)
    return;
  rectangle->filled = true;
  setBoundCursor(screen, rectangle->x, rectangle->x + rectangle->width - 1,
                 rectangle->y, rectangle->y + rectangle->height - 1);
  writeCommand(screen, ST7789_RAMWR);
  screen->CSPort->BSRR = (1 << screen->CSPin << 16);
  screen->DCPort->BSRR = (1 << screen->DCPin); // Set for data
  for (size_t i = 0; i < rectangle->height * rectangle->width; i++) {
    SPI1Transfer((uint8_t)(color >> 8)); // Send high byte
    SPI1Transfer((uint8_t)color);        // Send low byte
  }
  screen->CSPort->BSRR = (1 << screen->CSPin);
}
