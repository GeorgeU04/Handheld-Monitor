#ifndef DS3231S_H
#define DS3231S_H

#include <stdint.h>

#define DS3231_ADDRESS (0x68 << 1)

struct DS3231s {
  uint8_t seconds;
  uint8_t minutes;
  uint8_t hours;
  uint8_t isPM;
  uint8_t is12Mode;
  uint8_t day;
  uint8_t date;
  uint8_t month;
  uint8_t year;
};

extern uint8_t days[][4];

uint8_t *getDayString(uint8_t day);
void setDate(uint8_t day, uint8_t date, uint8_t month, uint8_t year);
void setTime(uint8_t hours, uint8_t minutes, uint8_t seconds, uint8_t is12Mode,
             uint8_t isPM);
void readData(uint8_t *time);
void parseData(struct DS3231s *clock, uint8_t *data);

#endif // !DS3231S_H
