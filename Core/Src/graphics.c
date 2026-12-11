#include "graphics.h"
#include "SPI.h"
#include "ST7789.h"
#include <math.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

// TODO: Make shapes return objects so they can be edited after creation,
// specifically for bar to fill it when loading or showing temp
// Also create structs for them to be easily manipulated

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

void drawBar(const struct ST7789 *screen, uint16_t x, uint16_t y,
             uint16_t length, uint16_t height, uint16_t color) {
  drawHorizontalLine(screen, x, y, length - 1, color);
  drawHorizontalLine(screen, x, y + height - 1, length - 1, color);
  drawHalfCircle(screen, x, y + height / 2, height / 2, color, ROTATE_90);
  drawHalfCircle(screen, x + length - 1, y + height / 2, height / 2, color,
                 ROTATE_270);
  screen->CSPort->BSRR = (1 << screen->CSPin);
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
