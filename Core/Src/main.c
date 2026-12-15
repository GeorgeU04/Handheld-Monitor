#include "main.h"
#include "BME280.h"
#include "DS3231S.h"
#include "I2C.h"
#include "SPI.h"
#include "ST7789.h"
#include "Timer.h"
#include "USART.h"
#include "font.h"
#include "graphics.h"
#include "stm32l432xx.h"
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

void clockInit(void) {
  FLASH->ACR |= FLASH_ACR_PRFTEN | FLASH_ACR_ICEN;

  RCC->CR |= RCC_CR_MSIRGSEL;
  RCC->CR = (RCC->CR & ~RCC_CR_MSIRANGE) | RCC_CR_MSIRANGE_8; // 16 MHz
  while ((RCC->CR & RCC_CR_MSIRDY) == 0) {
  }

  SystemCoreClock = 16000000U;
}

void pinInit(void) {
  /*
   * Enable GPIO clocks
   */
  RCC->AHB2ENR |= RCC_AHB2ENR_GPIOAEN; // Enable GPIOA
  RCC->AHB2ENR |= RCC_AHB2ENR_GPIOBEN; // Enable GPIOB

  /*
   * ============================================================
   * USART2
   * ============================================================
   */

  /*
   * PA2 - USART2_TX - AF7
   */
  GPIOA->MODER &= ~GPIO_MODER_MODER2;  // Clear PA2 mode
  GPIOA->MODER |= GPIO_MODER_MODER2_1; // Set PA2 as alternate function

  GPIOA->OTYPER &= ~GPIO_OTYPER_OT2;      // Set PA2 push-pull
  GPIOA->OSPEEDR |= GPIO_OSPEEDR_OSPEED2; // Set PA2 very high speed
  GPIOA->PUPDR &= ~GPIO_PUPDR_PUPD2;      // Set PA2 no pull-up/down

  GPIOA->AFR[0] &= ~GPIO_AFRL_AFSEL2; // Clear PA2 alternate function
  GPIOA->AFR[0] |= (0b0111 << GPIO_AFRL_AFSEL2_Pos); // Set PA2 AF7 USART2_TX

  /*
   * PA15 - USART2_RX - AF3
   */
  GPIOA->MODER &= ~GPIO_MODER_MODER15;  // Clear PA15 mode
  GPIOA->MODER |= GPIO_MODER_MODER15_1; // Set PA15 as alternate function

  GPIOA->OTYPER &= ~GPIO_OTYPER_OT15;      // Set PA15 push-pull
  GPIOA->OSPEEDR |= GPIO_OSPEEDR_OSPEED15; // Set PA15 very high speed
  GPIOA->PUPDR &= ~GPIO_PUPDR_PUPD15;      // Set PA15 no pull-up/down

  GPIOA->AFR[1] &= ~GPIO_AFRH_AFSEL15; // Clear PA15 alternate function
  GPIOA->AFR[1] |= (0b0011 << GPIO_AFRH_AFSEL15_Pos); // Set PA15 AF3 USART2_RX

  /*
   * ============================================================
   * I2C1
   * ============================================================
   *
   */

  /*
   * PA9 - I2C1_SCL - AF4
   */
  GPIOA->MODER &= ~GPIO_MODER_MODER9;  // Clear PA9 mode
  GPIOA->MODER |= GPIO_MODER_MODER9_1; // Set PA9 as alternate function

  GPIOA->OTYPER &= ~GPIO_OTYPER_OT9;
  GPIOA->OTYPER |= GPIO_OTYPER_OT9;       // Set PA9 as open drain
  GPIOA->OSPEEDR |= GPIO_OSPEEDR_OSPEED9; // Set PA9 very high speed
  GPIOA->PUPDR &= ~GPIO_PUPDR_PUPD9;      // Set PA9 no pull-up/down

  GPIOA->AFR[1] &= ~GPIO_AFRH_AFSEL9; // Clear PA9 alternate function
  GPIOA->AFR[1] |= (0b0100 << GPIO_AFRH_AFSEL9_Pos); // Set PA9 AF4 I2C1_SCL

  /*
   * PA10 - I2C1_SDA - AF4
   */
  GPIOA->MODER &= ~GPIO_MODER_MODER10;  // Clear PA10 mode
  GPIOA->MODER |= GPIO_MODER_MODER10_1; // Set PA10 as alternate function

  GPIOA->OTYPER &= ~GPIO_OTYPER_OT10;
  GPIOA->OTYPER |= GPIO_OTYPER_OT10;       // Set PA10 as open drain
  GPIOA->OSPEEDR |= GPIO_OSPEEDR_OSPEED10; // Set PA10 very high speed
  GPIOA->PUPDR &= ~GPIO_PUPDR_PUPD10;      // Set PA10 no pull-up/down

  GPIOA->AFR[1] &= ~GPIO_AFRH_AFSEL10; // Clear PA10 alternate function
  GPIOA->AFR[1] |= (0b0100 << GPIO_AFRH_AFSEL10_Pos); // Set PA10 AF4 I2C1_SDA

  /*
   * ============================================================
   * SPI1
   * ============================================================
   */

  /*
   * PB3 - SPI1_SCK - AF5
   */
  GPIOB->MODER &= ~GPIO_MODER_MODER3;  // Clear PB3 mode
  GPIOB->MODER |= GPIO_MODER_MODER3_1; // Set PB3 as alternate function

  GPIOB->OTYPER &= ~GPIO_OTYPER_OT3;      // Set PB3 push-pull
  GPIOB->OSPEEDR |= GPIO_OSPEEDR_OSPEED3; // Set PB3 very high speed
  GPIOB->PUPDR &= ~GPIO_PUPDR_PUPD3;      // Set PB3 no pull-up/down

  GPIOB->AFR[0] &= ~GPIO_AFRL_AFSEL3; // Clear PB3 alternate function
  GPIOB->AFR[0] |= (0b0101 << GPIO_AFRL_AFSEL3_Pos); // Set PB3 AF5 SPI1_SCK

  /*
   * PB4 - SPI1_MISO - AF5
   *
   */
  GPIOB->MODER &= ~GPIO_MODER_MODER4;  // Clear PB4 mode
  GPIOB->MODER |= GPIO_MODER_MODER4_1; // Set PB4 as alternate function

  GPIOB->OTYPER &= ~GPIO_OTYPER_OT4;      // Set PB4 push-pull
  GPIOB->OSPEEDR |= GPIO_OSPEEDR_OSPEED4; // Set PB4 very high speed
  GPIOB->PUPDR &= ~GPIO_PUPDR_PUPD4;      // Set PB4 no pull-up/down

  GPIOB->AFR[0] &= ~GPIO_AFRL_AFSEL4; // Clear PB4 alternate function
  GPIOB->AFR[0] |= (0b0101 << GPIO_AFRL_AFSEL4_Pos); // Set PB4 AF5 SPI1_MISO

  /*
   * PB5 - SPI1_MOSI - AF5
   */
  GPIOB->MODER &= ~GPIO_MODER_MODER5;  // Clear PB5 mode
  GPIOB->MODER |= GPIO_MODER_MODER5_1; // Set PB5 as alternate function

  GPIOB->OTYPER &= ~GPIO_OTYPER_OT5;      // Set PB5 push-pull
  GPIOB->OSPEEDR |= GPIO_OSPEEDR_OSPEED5; // Set PB5 very high speed
  GPIOB->PUPDR &= ~GPIO_PUPDR_PUPD5;      // Set PB5 no pull-up/down

  GPIOB->AFR[0] &= ~GPIO_AFRL_AFSEL5; // Clear PB5 alternate function
  GPIOB->AFR[0] |= (0b0101 << GPIO_AFRL_AFSEL5_Pos); // Set PB5 AF5 SPI1_MOSI

  /*
   * ============================================================
   * ST7789 Display Control Pins
   * ============================================================
   */

  /*
   * PA11 - ST7789 CS
   */
  GPIOA->MODER &= ~GPIO_MODER_MODER11;  // Clear PA11 mode
  GPIOA->MODER |= GPIO_MODER_MODER11_0; // Set PA11 as output

  GPIOA->OTYPER &= ~GPIO_OTYPER_OT11;       // Set PA11 push-pull
  GPIOA->OSPEEDR &= ~GPIO_OSPEEDR_OSPEED11; // Set PA11 low speed
  GPIOA->PUPDR &= ~GPIO_PUPDR_PUPD11;       // Set PA11 no pull-up/down

  /*
   * PA8 - ST7789 DC
   */
  GPIOA->MODER &= ~GPIO_MODER_MODER8;  // Clear PA8 mode
  GPIOA->MODER |= GPIO_MODER_MODER8_0; // Set PA8 as output

  GPIOA->OTYPER &= ~GPIO_OTYPER_OT8;       // Set PA8 push-pull
  GPIOA->OSPEEDR &= ~GPIO_OSPEEDR_OSPEED8; // Set PA8 low speed
  GPIOA->PUPDR &= ~GPIO_PUPDR_PUPD8;       // Set PA8 no pull-up/down

  /*
   * PB1 - ST7789 RESET
   */
  GPIOB->MODER &= ~GPIO_MODER_MODER1;  // Clear PB1 mode
  GPIOB->MODER |= GPIO_MODER_MODER1_0; // Set PB1 as output

  GPIOB->OTYPER &= ~GPIO_OTYPER_OT1;       // Set PB1 push-pull
  GPIOB->OSPEEDR &= ~GPIO_OSPEEDR_OSPEED1; // Set PB1 low speed
  GPIOB->PUPDR &= ~GPIO_PUPDR_PUPD1;       // Set PB1 no pull-up/down

  /*
   * ============================================================
   * BME280 Control Pins
   * ============================================================
   */

  /*
   * PB0 - BME280 CS
   */
  GPIOB->MODER &= ~GPIO_MODER_MODER0;  // Clear PB0 mode
  GPIOB->MODER |= GPIO_MODER_MODER0_0; // Set PB0 as output

  GPIOB->OTYPER &= ~GPIO_OTYPER_OT0;       // Set PB0 push-pull
  GPIOB->OSPEEDR &= ~GPIO_OSPEEDR_OSPEED0; // Set PB0 low speed
  GPIOB->PUPDR &= ~GPIO_PUPDR_PUPD0;       // Set PB0 no pull-up/down

  GPIOA->BSRR = GPIO_BSRR_BS11; // ST7789 CS high (idle)
  GPIOB->BSRR = GPIO_BSRR_BS0;  // BME280 CS high (idle)

  GPIOA->BSRR = GPIO_BSRR_BS8; // ST7789 DC high - data mode
  GPIOB->BSRR = GPIO_BSRR_BS1; // ST7789 RESET high
}

#define UI_AMBER 0xFD85
#define UI_GOLD 0xFE28
#define UI_MINT 0x66AF
#define UI_CORAL 0xF3CC
#define UI_DIM 0x94F5
#define UI_RULE 0x31A7
#define UI_PILL 0xEF7E
#define UI_INK 0x10C4
#define UI_TEMP 0x5D5D
#define UI_TEMP_EDGE 0xB69D
#define UI_HUM 0x3E36
#define UI_HUM_EDGE 0xA6FA
#define UI_PRES 0xB4DC
#define UI_PRES_EDGE 0xD61D
#define UI_THERM 0xE2A9
#define UI_TUBE 0xDF1C
#define UI_NEEDLE 0xEF3F
#define UI_TRACK 0x2125
#define UI_SUN_CORE 0xFF75
#define UI_HOT_CORE 0xFE31
#define UI_PALE 0xBEBD
#define UI_PALE_RAY 0x8DBA
#define UI_CLOUD 0xFFFF
#define UI_CLOUD_MID 0xD71D
#define UI_CLOUD_SHADE 0x9516
#define UI_STORM 0x7433
#define UI_STORM_MID 0x4AEE
#define UI_STORM_DARK 0x31EA
#define UI_BOLT 0xFEAB
#define UI_DROP 0x4DFA

enum skyKind {
  SKY_CLEAR = 0,
  SKY_COLD,
  SKY_HOT,
  SKY_PARTLY,
  SKY_PARTLY_COLD,
  SKY_CLOUD,
  SKY_RAIN,
  SKY_STORM
};

static uint8_t percentBetween(int32_t value, int32_t low, int32_t high) {
  if (high <= low || value <= low)
    return 0;
  if (value >= high)
    return 100;
  return (uint8_t)(((value - low) * 100) / (high - low));
}

static void comfortWord(int32_t tempC, int32_t humidity, uint8_t *out) {
  const char *word = "Fair";

  if (humidity >= 70)
    word = "Damp";
  else if (humidity <= 30)
    word = "Dry ";
  else if (tempC < 17)
    word = "Cool";
  else if (tempC < 25)
    word = "Fair";
  else if (tempC < 29)
    word = "Warm";
  else
    word = "Hot ";

  out[0] = (uint8_t)word[0];
  out[1] = (uint8_t)word[1];
  out[2] = (uint8_t)word[2];
  out[3] = (uint8_t)word[3];
  out[4] = '\0';
}

static void placeText(const struct ST7789 *screen, struct text *field,
                      uint8_t *text, const struct font *font, uint16_t x,
                      uint16_t y, uint16_t color, uint16_t bg) {
  uint16_t saved = currentBackgroundColor;
  currentBackgroundColor = bg;
  if (field->font == NULL)
    *field = drawText(screen, text, font, x, y, color);
  else
    updateText(screen, field, text, color);
  currentBackgroundColor = saved;
}

static void setBar(const struct ST7789 *screen, struct bar *bar,
                   uint8_t percent, uint16_t color) {
  uint16_t saved = currentBackgroundColor;
  currentBackgroundColor = UI_TRACK;
  fillBar(screen, bar, percent, color);
  currentBackgroundColor = saved;
}

static void drawThermometer(const struct ST7789 *screen, uint16_t x,
                            uint16_t y) {
  fillCircle(screen, (int16_t)(x + 6), (int16_t)(y + 13), 4, UI_THERM);
  drawRectangle(screen, (uint16_t)(x + 5), (uint16_t)(y + 1), 4, 10, true,
                UI_TUBE);
  drawRectangle(screen, (uint16_t)(x + 6), (uint16_t)(y + 5), 2, 6, true,
                UI_THERM);
}

static void drawDroplet(const struct ST7789 *screen, uint16_t cx,
                        uint16_t top) {
  fillCircle(screen, (int16_t)cx, (int16_t)(top + 10), 5, UI_HUM);
  for (uint8_t i = 0; i < 9; i++) {
    uint16_t half = (uint16_t)((i * 4) / 8);
    if (half < 1)
      half = 1;
    drawHorizontalLine(screen, (uint16_t)(cx - half), (uint16_t)(top + i),
                       (uint16_t)(half * 2 + 1), UI_HUM);
  }
}

static void drawGauge(const struct ST7789 *screen, uint16_t cx, uint16_t cy) {
  fillCircle(screen, (int16_t)cx, (int16_t)cy, 7, UI_PRES);
  fillCircle(screen, (int16_t)cx, (int16_t)cy, 4, ST7789_BLACK);
  for (uint8_t i = 0; i < 5; i++)
    drawHorizontalLine(screen, (uint16_t)(cx + i), (uint16_t)(cy - i), 2,
                       UI_NEEDLE);
}

static int16_t iabs16(int16_t value) {
  return value < 0 ? (int16_t)(-value) : value;
}

static void brush(const struct ST7789 *screen, int16_t x, int16_t y,
                  uint16_t color) {
  for (int8_t row = -1; row <= 1; row++) {
    int16_t yy = (int16_t)(y + row);
    int16_t x0 = (int16_t)(x - 1);
    int16_t x1 = (int16_t)(x + 1);
    if (yy < 0 || yy >= (int16_t)ST7789_HEIGHT)
      continue;
    if (x0 < 0)
      x0 = 0;
    if (x1 >= (int16_t)ST7789_WIDTH)
      x1 = (int16_t)ST7789_WIDTH - 1;
    if (x0 > x1)
      continue;
    drawHorizontalLine(screen, (uint16_t)x0, (uint16_t)yy,
                       (uint16_t)(x1 - x0 + 1), color);
  }
}

static void drawStroke(const struct ST7789 *screen, int16_t x0, int16_t y0,
                       int16_t x1, int16_t y1, uint16_t color) {
  int16_t dx = iabs16((int16_t)(x1 - x0));
  int16_t sx = x0 < x1 ? 1 : -1;
  int16_t dy = (int16_t)(-iabs16((int16_t)(y1 - y0)));
  int16_t sy = y0 < y1 ? 1 : -1;
  int16_t err = (int16_t)(dx + dy);

  for (uint8_t step = 0; step < 80; step++) {
    brush(screen, x0, y0, color);
    if (x0 == x1 && y0 == y1)
      break;
    int16_t doubled = (int16_t)(2 * err);
    if (doubled >= dy) {
      err = (int16_t)(err + dy);
      x0 = (int16_t)(x0 + sx);
    }
    if (doubled <= dx) {
      err = (int16_t)(err + dx);
      y0 = (int16_t)(y0 + sy);
    }
  }
}

static const int8_t kRayX[8] = {100, 71, 0, -71, -100, -71, 0, 71};
static const int8_t kRayY[8] = {0, 71, 100, 71, 0, -71, -100, -71};

static void drawRays(const struct ST7789 *screen, int16_t cx, int16_t cy,
                     int16_t inner, int16_t outer, uint16_t color) {
  for (uint8_t i = 0; i < 8; i++) {
    int16_t x0 = (int16_t)(cx + ((int32_t)kRayX[i] * inner) / 100);
    int16_t y0 = (int16_t)(cy + ((int32_t)kRayY[i] * inner) / 100);
    int16_t x1 = (int16_t)(cx + ((int32_t)kRayX[i] * outer) / 100);
    int16_t y1 = (int16_t)(cy + ((int32_t)kRayY[i] * outer) / 100);
    drawStroke(screen, x0, y0, x1, y1, color);
  }
}

static void drawSun(const struct ST7789 *screen, int16_t cx, int16_t cy,
                    int16_t inner, int16_t outer, uint16_t body, uint16_t core,
                    uint16_t rayColor) {
  drawRays(screen, cx, cy, inner, outer, rayColor);
  fillCircle(screen, cx, cy, inner, body);
  fillCircle(screen, cx, cy, (int16_t)(inner / 2), core);
}

static void drawCloud(const struct ST7789 *screen, int16_t cx, int16_t cy,
                      uint16_t light, uint16_t mid, uint16_t dark) {
  fillCircle(screen, (int16_t)(cx + 8), (int16_t)(cy + 12), 22, dark);
  fillCircle(screen, (int16_t)(cx - 18), (int16_t)(cy + 10), 16, dark);
  fillCircle(screen, (int16_t)(cx + 30), (int16_t)(cy + 10), 14, dark);
  fillCircle(screen, (int16_t)(cx - 22), (int16_t)(cy + 2), 18, mid);
  fillCircle(screen, (int16_t)(cx + 6), (int16_t)(cy + 4), 22, light);
  fillCircle(screen, (int16_t)(cx + 32), (int16_t)(cy + 2), 15, mid);
  fillCircle(screen, (int16_t)(cx - 4), (int16_t)(cy - 14), 15, light);
  fillCircle(screen, (int16_t)(cx + 16), (int16_t)(cy - 12), 13, light);
}

static void drawDrop(const struct ST7789 *screen, int16_t cx, int16_t top,
                     int16_t height, uint16_t color) {
  int16_t radius = (int16_t)(height / 3);
  int16_t span;
  if (radius < 2)
    radius = 2;
  fillCircle(screen, cx, (int16_t)(top + height - radius), radius, color);
  span = (int16_t)(height - radius);
  if (span < 1)
    return;
  for (int16_t i = 0; i < span; i++) {
    int16_t half = (int16_t)((i * radius) / span);
    if (half < 1)
      half = 1;
    drawHorizontalLine(screen, (uint16_t)(cx - half), (uint16_t)(top + i),
                       (uint16_t)(half * 2 + 1), color);
  }
}

static uint8_t skyFor(int32_t tempC, int32_t humidity, int32_t pressure) {
  uint8_t cold = tempC < 16;

  if (humidity >= 70 && pressure < 1006)
    return SKY_STORM;
  if (humidity >= 68)
    return SKY_RAIN;
  if (pressure < 1000 || humidity >= 58)
    return SKY_CLOUD;
  if (pressure < 1012 || humidity >= 45)
    return cold ? SKY_PARTLY_COLD : SKY_PARTLY;
  if (tempC >= 27)
    return SKY_HOT;
  if (cold)
    return SKY_COLD;
  return SKY_CLEAR;
}

static void drawSky(const struct ST7789 *screen, uint8_t kind) {
  static uint8_t lastKind = 0xFF;
  const int16_t cx = 120;
  const int16_t cy = 230;

  if (kind == lastKind)
    return;
  lastKind = kind;

  drawRectangle(screen, 0, 154, ST7789_WIDTH, 166, true, ST7789_BLACK);
  switch (kind) {
  case SKY_COLD:
    drawSun(screen, cx, cy, 24, 44, UI_PALE, ST7789_WHITE, UI_PALE_RAY);
    break;
  case SKY_HOT:
    drawSun(screen, cx, cy, 34, 62, UI_CORAL, UI_HOT_CORE, UI_AMBER);
    break;
  case SKY_PARTLY:
    drawSun(screen, (int16_t)(cx - 16), (int16_t)(cy - 10), 24, 44, UI_GOLD,
            UI_SUN_CORE, UI_AMBER);
    drawCloud(screen, (int16_t)(cx + 10), (int16_t)(cy + 16), UI_CLOUD,
              UI_CLOUD_MID, UI_CLOUD_SHADE);
    break;
  case SKY_PARTLY_COLD:
    drawSun(screen, (int16_t)(cx - 16), (int16_t)(cy - 10), 24, 44, UI_PALE,
            ST7789_WHITE, UI_PALE_RAY);
    drawCloud(screen, (int16_t)(cx + 10), (int16_t)(cy + 16), UI_CLOUD,
              UI_CLOUD_MID, UI_CLOUD_SHADE);
    break;
  case SKY_CLOUD:
    drawCloud(screen, cx, cy, UI_CLOUD, UI_CLOUD_MID, UI_CLOUD_SHADE);
    break;
  case SKY_RAIN:
    drawCloud(screen, cx, (int16_t)(cy - 16), UI_CLOUD, UI_CLOUD_MID,
              UI_CLOUD_SHADE);
    drawDrop(screen, (int16_t)(cx - 24), (int16_t)(cy + 22), 16, UI_DROP);
    drawDrop(screen, cx, (int16_t)(cy + 28), 20, UI_DROP);
    drawDrop(screen, (int16_t)(cx + 22), (int16_t)(cy + 20), 14, UI_DROP);
    break;
  case SKY_STORM:
    drawCloud(screen, cx, (int16_t)(cy - 18), UI_STORM, UI_STORM_MID,
              UI_STORM_DARK);
    drawStroke(screen, (int16_t)(cx + 2), (int16_t)(cy + 6), (int16_t)(cx - 6),
               (int16_t)(cy + 22), UI_BOLT);
    drawStroke(screen, (int16_t)(cx - 6), (int16_t)(cy + 22), (int16_t)(cx + 4),
               (int16_t)(cy + 20), UI_BOLT);
    drawStroke(screen, (int16_t)(cx + 4), (int16_t)(cy + 20), (int16_t)(cx - 8),
               (int16_t)(cy + 42), UI_BOLT);
    drawDrop(screen, (int16_t)(cx - 28), (int16_t)(cy + 20), 16, UI_DROP);
    drawDrop(screen, (int16_t)(cx + 24), (int16_t)(cy + 18), 18, UI_DROP);
    break;
  case SKY_CLEAR:
  default:
    drawSun(screen, cx, cy, 28, 52, UI_GOLD, UI_SUN_CORE, UI_AMBER);
    break;
  }
}

static void drawChrome(const struct ST7789 *screen, struct bar *tempBar,
                       struct bar *humidBar, struct bar *pressureBar) {
  uint8_t colon[] = ":";
  uint8_t unit[] = "C";
  uint8_t pressureUnit[] = "hPa";

  fillRoundRect(screen, 176, 42, 58, 20, UI_PILL);
  drawText(screen, colon, &largeFont, 50, 12, UI_GOLD);
  drawText(screen, unit, &largeFont, 216, 13, UI_AMBER);
  drawHorizontalLine(screen, 12, 70, 216, UI_RULE);

  drawThermometer(screen, 10, 80);
  drawDroplet(screen, 18, 106);
  drawGauge(screen, 18, 141);

  *tempBar = drawBar(screen, 34, 84, 114, 12, 0, UI_TEMP, UI_TEMP_EDGE);
  *humidBar = drawBar(screen, 34, 110, 114, 12, 0, UI_HUM, UI_HUM_EDGE);
  *pressureBar = drawBar(screen, 34, 136, 114, 12, 0, UI_PRES, UI_PRES_EDGE);
  drawText(screen, pressureUnit, &mediumFont, 208, 135, UI_DIM);
}

static void refreshDisplay(const struct ST7789 *screen,
                           const struct DS3231s *clock,
                           const struct BME280 *sensor, struct bar *tempBar,
                           struct bar *humidBar, struct bar *pressureBar) {
  static struct text hoursText;
  static struct text minutesText;
  static struct text ampmText;
  static struct text heroText;
  static struct text dateText;
  static struct text dayText;
  static struct text comfortText;
  static struct text tempText;
  static struct text humidText;
  static struct text pressureText;
  uint8_t buffer[16];
  uint8_t comfort[5];
  uint8_t unknownDay[] = "---";
  int32_t tempC = sensor->data.temperature / 100;
  int32_t humidity = (int32_t)(sensor->data.humidity / 1024U);
  int32_t pressure = (int32_t)(sensor->data.pressure / 256U / 100U);
  uint8_t *day = unknownDay;

  if (humidity > 100)
    humidity = 100;
  if (clock->day >= 1 && clock->day <= 7)
    day = getDayString(clock->day);

  snprintf((char *)buffer, sizeof(buffer), "%02d", clock->hours);
  placeText(screen, &hoursText, buffer, &extraLargeFont, 12, 8, ST7789_WHITE,
            ST7789_BLACK);
  snprintf((char *)buffer, sizeof(buffer), "%02d", clock->minutes);
  placeText(screen, &minutesText, buffer, &extraLargeFont, 66, 8, UI_GOLD,
            ST7789_BLACK);

  if (clock->is12Mode) {
    snprintf((char *)buffer, sizeof(buffer), "%s", clock->isPM ? "PM" : "AM");
    placeText(screen, &ampmText, buffer, &mediumFont, 106, 15, UI_GOLD,
              ST7789_BLACK);
  }

  snprintf((char *)buffer, sizeof(buffer), "%3d", (int)tempC);
  placeText(screen, &heroText, buffer, &extraLargeFont, 158, 8, ST7789_WHITE,
            ST7789_BLACK);
  snprintf((char *)buffer, sizeof(buffer), "%02d/%02d/20%02d", clock->month,
           clock->date, clock->year);
  placeText(screen, &dateText, buffer, &largeFont, 8, 44, ST7789_WHITE,
            ST7789_BLACK);
  placeText(screen, &dayText, day, &largeFont, 134, 44, UI_MINT, ST7789_BLACK);

  comfortWord(tempC, humidity, comfort);
  placeText(screen, &comfortText, comfort, &mediumFont, 189, 46, UI_INK,
            UI_PILL);

  snprintf((char *)buffer, sizeof(buffer), "%3dC", (int)tempC);
  placeText(screen, &tempText, buffer, &largeFont, 156, 80, ST7789_WHITE,
            ST7789_BLACK);
  snprintf((char *)buffer, sizeof(buffer), "%3d%%", (int)humidity);
  placeText(screen, &humidText, buffer, &largeFont, 156, 106, ST7789_WHITE,
            ST7789_BLACK);
  snprintf((char *)buffer, sizeof(buffer), "%4d", (int)pressure);
  placeText(screen, &pressureText, buffer, &largeFont, 156, 132, ST7789_WHITE,
            ST7789_BLACK);

  setBar(screen, tempBar, percentBetween(tempC, 0, 40), UI_TEMP);
  setBar(screen, humidBar, percentBetween(humidity, 0, 100), UI_HUM);
  setBar(screen, pressureBar, percentBetween(pressure, 960, 1040), UI_PRES);
  drawSky(screen, skyFor(tempC, humidity, pressure));
}

int main(void) {
  pinInit();
  clockInit();
  TIMER2Init();
  USART2Init(115200);
  SPI1Init();
  I2C1Init();

  struct BME280 sensor = {0};
  struct ST7789 screen = {0};
  struct DS3231s clock = {0};
  struct bar tempBar = {0};
  struct bar humidBar = {0};
  struct bar pressureBar = {0};
  uint8_t data[7] = {0};
  initST7789Screen(&screen, GPIOA, 11, GPIOA, 8, GPIOB, 1);
  ST7789setup(&screen);
  initBME280(&sensor, GPIOB, 0);
  setBackgroundColor(&screen, ST7789_BLACK);
  drawChrome(&screen, &tempBar, &humidBar, &pressureBar);

  while (1) {
    readData(data);
    parseData(&clock, data);
    readWeatherData(&sensor);
    refreshDisplay(&screen, &clock, &sensor, &tempBar, &humidBar, &pressureBar);
    delayMS(500);
  }
  return 0;
}
