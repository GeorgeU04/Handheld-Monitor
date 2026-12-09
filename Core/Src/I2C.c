#include "I2C.h"
#include "stm32l432xx.h"
#include <stdint.h>

void I2C1Init(void) {
  RCC->APB1ENR1 |= RCC_APB1ENR1_I2C1EN;          // Enable I2C1
  I2C1->TIMINGR &= ~(I2C_TIMINGR_PRESC_Msk);     // Clear prescaler
  I2C1->TIMINGR |= (3 << I2C_TIMINGR_PRESC_Pos); // Set precaler
  I2C1->TIMINGR &= ~(I2C_TIMINGR_SCLDEL_Msk);
  I2C1->TIMINGR |= (4 << I2C_TIMINGR_SCLDEL_Pos); // Set SCL delay
  I2C1->TIMINGR &= ~(I2C_TIMINGR_SDADEL_Msk);
  I2C1->TIMINGR |= (2 << I2C_TIMINGR_SDADEL_Pos); // Set SDA delay
  I2C1->TIMINGR &= ~(I2C_TIMINGR_SCLH_Msk);
  I2C1->TIMINGR |= (17 << I2C_TIMINGR_SCLH_Pos); // Set SCL high period
  I2C1->TIMINGR &= ~(I2C_TIMINGR_SCLL_Msk);
  I2C1->TIMINGR |= (21 << I2C_TIMINGR_SCLL_Pos); // Set SCL low period
  I2C1->CR2 |= I2C_CR2_AUTOEND; // Set auto end so stop is automatically sent
                                // after N bytes
  I2C1->CR1 |= I2C_CR1_PE;      // Enable I2C
};

void I2C1Read(uint8_t deviceAddress, uint8_t memAddress, uint8_t *data,
              size_t dataSize) {
  I2C1->CR2 &= ~(I2C_CR2_NBYTES_Msk);
  I2C1->CR2 |= ((dataSize + 1) << I2C_CR2_NBYTES_Pos); // Read N byte
  I2C1->CR2 |= (1 << I2C_CR2_RD_WRN_Pos);              // Read transfer
  I2C1->CR2 &= ~(I2C_CR2_SADD_Msk);
  I2C1->CR2 |= (deviceAddress << I2C_CR2_SADD_Pos); // Set slave address
  I2C1->CR2 |= (I2C_CR2_START);                     // Send start

  while (!(I2C1->ISR & I2C_ISR_TXE)) // Wait for empty register
    ;
  I2C1->TXDR = memAddress;

  for (size_t i = 0; i < dataSize; i++) {
    while (!(I2C1->ISR & I2C_ISR_RXNE)) // Wait for full register
      ;
    data[i] = I2C1->RXDR;
  }
}

// device address is assumed to be shifted left by 1
void I2CWrite(uint8_t deviceAddress, uint8_t memAddress, uint8_t *data,
              size_t dataSize) {
  I2C1->CR2 &= ~(I2C_CR2_NBYTES_Msk);
  I2C1->CR2 |= ((dataSize + 1) << I2C_CR2_NBYTES_Pos); // Transmit N byte
  I2C1->CR2 |= (0 << I2C_CR2_RD_WRN_Pos);              // Write transfer
  I2C1->CR2 &= ~(I2C_CR2_SADD_Msk);
  I2C1->CR2 |= (deviceAddress << I2C_CR2_SADD_Pos); // Set slave address
  I2C1->CR2 |= (I2C_CR2_START);                     // Send start

  while (!(I2C1->ISR & I2C_ISR_TXE)) // Wait for empty register
    ;
  I2C1->TXDR = memAddress;

  for (size_t i = 0; i < dataSize; i++) {
    while (!(I2C1->ISR & I2C_ISR_TXE)) // Wait for empty register
      ;
    I2C1->TXDR = data[i];
  }

  while (!(I2C1->ISR & I2C_ISR_TC))
    ;
  I2C1->ISR |= I2C_ISR_TC;
}
