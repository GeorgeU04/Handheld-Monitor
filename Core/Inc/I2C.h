#ifndef I2C_H
#define I2C_H

#include <stddef.h>
#include <stdint.h>
void I2C1Init(void);
void I2C1Read(uint8_t deviceAddress, uint8_t memAddress, uint8_t *data,
              size_t dataSize);
void I2C1Write(uint8_t deviceAddress, uint8_t memAddress, uint8_t *data,
               size_t dataSize);

#endif // !I2C_H
