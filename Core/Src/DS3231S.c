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
  uint8_t time[3];

  time[0] = ((seconds / 10) << 4) | (seconds % 10);
  time[1] = ((minutes / 10) << 4) | (minutes % 10);

  if (is12Mode) {
    time[2] =
        ((is12Mode << 6) | (isPM << 5) | (hours / 10) << 4) | (hours % 10);
  } else {
    time[2] = ((hours / 10) << 4) | (hours % 10);
  }
  I2C1Write(DS3231_ADDRESS, 0x00, time, 3);
}

void setDay(uint8_t day) {
  day = ((day / 10) << 4) | (day % 10);
  I2C1Write(DS3231_ADDRESS, 0x03, &day, 1);
}

void readDayData(uint8_t *day) { I2C1Read(DS3231_ADDRESS, 0x03, day, 1); }

void readTimeData(uint8_t *time) { I2C1Read(DS3231_ADDRESS, 0x00, time, 4); }

void parseTime(struct DS3231s *clock, uint8_t *time) {
  uint8_t seconds = 0;
  uint8_t minutes = 0;
  uint8_t hours = 0;
  // Seconds
  seconds = ((time[0] >> 4) * 10) + (time[0] & 0b1111);
  clock->seconds = seconds;
  // Minutes
  minutes = ((time[1] >> 4) * 10) + (time[1] & 0b1111);
  clock->minutes = minutes;
  // Hours
  if (time[2] & 0b01000000) { // 12 hour
    clock->is12Mode = 1;
    clock->isPM = time[2] & 0b00100000 ? 1 : 0;
    hours = (((time[2] & 0b11111) >> 4) * 10) + (time[2] & 0b1111);
    clock->hours = hours;
  } else { // 24 hour
    hours = ((time[2] >> 4) * 10) + (time[2] & 0b1111);
    clock->hours = hours;
    clock->isPM = 0;
    clock->is12Mode = 0;
  }
  // Day
  clock->day = time[3];
}
