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
#include "pete.h"
#include "stm32l432xx.h"
#include "weatherIcons.h"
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
  struct rectangle rect = {0};
  uint8_t data[7] = {0};
  initST7789Screen(&screen, GPIOA, 11, GPIOA, 8, GPIOB, 1);
  ST7789setup(&screen);
  initBME280(&sensor, GPIOB, 0);
  setBackgroundColor(&screen, ST7789_BLACK);

  uint8_t buffer[128];
  snprintf((char *)buffer, sizeof(buffer), "");
  struct text timeText =
      drawText(&screen, buffer, &largeFont, 0, 0, ST7789_WHITE);
  struct text dateText =
      drawText(&screen, buffer, &largeFont, 0, 20, ST7789_WHITE);
  struct text temperatureText =
      drawText(&screen, buffer, &largeFont, 0, 40, ST7789_WHITE);
  struct text pressureText =
      drawText(&screen, buffer, &largeFont, 0, 60, ST7789_WHITE);
  struct text humidityText =
      drawText(&screen, buffer, &largeFont, 0, 80, ST7789_WHITE);

  //   drawBitmap(&screen, 0, 0, CLOUD_WIDTH, CLOUD_HEIGHT, peteBitmap);
  //   rect = drawRectangle(&screen, 0, 0, 140, 140, false, ST7789_CYAN);
  //   fillRectangle(&screen, &rect, ST7789_CYAN);
  //    drawBar(&screen, 20, 260, 80, 10, ST7789_CYAN);
  //    drawHalfCircle(&screen, 100, 100, 20, ST7789_CYAN, ROTATE_90);
  while (1) {
    readData(data);
    parseData(&clock, data);
    readWeatherData(&sensor);
    snprintf((char *)buffer, sizeof(buffer), "%02d:%02d:%02d %s %s\r\n",
             clock.hours, clock.minutes, clock.seconds,
             clock.isPM ? "PM" : "AM", (char *)getDayString(clock.day));
    updateText(&screen, &timeText, buffer, ST7789_WHITE);
    snprintf((char *)buffer, sizeof(buffer), "%02d/%02d/20%d\r\n", clock.month,
             clock.date, clock.year);
    updateText(&screen, &dateText, buffer, ST7789_WHITE);
    snprintf((char *)buffer, sizeof(buffer), "%.02f C\r\n",
             sensor.data.temperature / 100.0f);
    updateText(&screen, &temperatureText, buffer, ST7789_WHITE);
    snprintf((char *)buffer, sizeof(buffer), "%.02f Pa\r\n",
             sensor.data.pressure / 256.0f / 100.0f);
    updateText(&screen, &pressureText, buffer, ST7789_WHITE);
    snprintf((char *)buffer, sizeof(buffer), "%.02f %%Rh\r\n",
             sensor.data.humidity / 1024.0f);
    updateText(&screen, &humidityText, buffer, ST7789_WHITE);
    delayMS(500);
  }
  return 0;
}
