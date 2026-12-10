#ifndef ST7789_H
#define ST7789_H

#include "stm32l4xx.h"
#include <stdint.h>

#define ST7789_WIDTH 240U
#define ST7789_HEIGHT 320U

struct ST7789 {
  GPIO_TypeDef *CSPort;
  GPIO_TypeDef *DCPort;
  GPIO_TypeDef *RSTPort;
  uint16_t CSPin;
  uint16_t DCPin;
  uint16_t RSTPin;
};

void initST7789Screen(struct ST7789 *screen, GPIO_TypeDef *CSPort,
                      uint16_t CSPin, GPIO_TypeDef *DCPort, uint16_t DCPin,
                      GPIO_TypeDef *RSTPort, uint16_t RSTPin);
void ST7789setup(const struct ST7789 *screen);

void fillSolid(const struct ST7789 *screen, uint16_t color);

void setCursorPosition(const struct ST7789 *screen, uint16_t x, uint16_t y);

void setBoundCursor(const struct ST7789 *screen, uint16_t x1, uint16_t x2,
                    uint16_t y1, uint16_t y2);

void writeCommand(const struct ST7789 *screen, uint8_t command);

// Defines from Adafuit's Library, I did not want to type them out
#define ST7789_NOP 0x00
#define ST7789_SWRESET 0x01
#define ST7789_RDDID 0x04
#define ST7789_RDDST 0x09

#define ST7789_SLPIN 0x10
#define ST7789_SLPOUT 0x11
#define ST7789_PTLON 0x12
#define ST7789_NORON 0x13

#define ST7789_INVOFF 0x20
#define ST7789_INVON 0x21
#define ST7789_DISPOFF 0x28
#define ST7789_DISPON 0x29
#define ST7789_CASET 0x2A
#define ST7789_RASET 0x2B
#define ST7789_RAMWR 0x2C
#define ST7789_RAMRD 0x2E

#define ST7789_PTLAR 0x30
#define ST7789_TEOFF 0x34
#define ST7789_TEON 0x35
#define ST7789_MADCTL 0x36
#define ST7789_COLMOD 0x3A

#define ST7789_MADCTL_MY 0x80
#define ST7789_MADCTL_MX 0x40
#define ST7789_MADCTL_MV 0x20
#define ST7789_MADCTL_ML 0x10
#define ST7789_MADCTL_BGR 0x08
#define ST7789_MADCTL_RGB 0x00

#define ST7789_RDID1 0xDA
#define ST7789_RDID2 0xDB
#define ST7789_RDID3 0xDC
#define ST7789_RDID4 0xDD

// Some ready-made 16-bit ('565') color settings:
#define ST7789_BLACK 0x0000
#define ST7789_WHITE 0xFFFF
#define ST7789_RED 0xF800
#define ST7789_GREEN 0x07E0
#define ST7789_BLUE 0x001F
#define ST7789_CYAN 0x07FF
#define ST7789_MAGENTA 0xF81F
#define ST7789_YELLOW 0xFFE0
#define ST7789_ORANGE 0xFC00

#endif // !ST7789_H
