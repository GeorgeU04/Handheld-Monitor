#include "DS3231S.h"
#include "I2C.h"
#include <stdint.h>

uint8_t days[][4] = {"Sun", "Mon", "Tue", "Wed", "Thu", "Fri", "Sat"};

uint8_t *getDayString(uint8_t day) {
  if (day > 7)
    return (uint8_t *)"Err";
  return days[day - 1];
}

void setTime(uint8_t hours, uint8_t minutes, uint8_t seconds, uint8_t is12Mode,
             uint8_t isPM) {
  uint8_t temp[3];

  temp[0] = ((seconds / 10) << 4) | (seconds % 10);
  temp[1] = ((minutes / 10) << 4) | (minutes % 10);

  if (is12Mode) {
    temp[2] =
        ((is12Mode << 6) | (isPM << 5) | (hours / 10) << 4) | (hours % 10);
  } else {
    temp[2] = ((hours / 10) << 4) | (hours % 10);
  }
  I2C1Write(DS3231_ADDRESS, 0x00, temp, 3);
}

void setDate(uint8_t day, uint8_t date, uint8_t month, uint8_t year) {
  uint8_t temp[4];

  temp[0] = day;
  temp[1] = ((date / 10) << 4) | (date % 10);
  temp[2] = ((month / 10) << 4) | (month % 10);
  temp[3] = ((year / 10) << 4) | (year % 10);
  I2C1Write(DS3231_ADDRESS, 0x03, temp, 4);
}

void readData(uint8_t *data) { I2C1Read(DS3231_ADDRESS, 0x00, data, 7); }

void parseData(struct DS3231s *clock, uint8_t *data) {
  // Seconds
  clock->seconds = ((data[0] >> 4) * 10) + (data[0] & 0b1111);
  // Minutes
  clock->minutes = ((data[1] >> 4) * 10) + (data[1] & 0b1111);
  // Hours
  if (data[2] & 0b01000000) { // 12 hour
    clock->is12Mode = 1;
    clock->isPM = data[2] & 0b00100000 ? 1 : 0;
    clock->hours = (((data[2] & 0b11111) >> 4) * 10) + (data[2] & 0b1111);
  } else { // 24 hour
    clock->hours = ((data[2] >> 4) * 10) + (data[2] & 0b1111);
    clock->isPM = 0;
    clock->is12Mode = 0;
  }
  // Date
  clock->day = data[3];
  clock->date = (((data[4] >> 4) * 10) + (data[4] & 0b1111));
  clock->month = (((data[5] >> 4) * 10) + (data[5] & 0b1111));
  clock->year = (((data[6] >> 4) * 10) + (data[6] & 0b1111));
}
