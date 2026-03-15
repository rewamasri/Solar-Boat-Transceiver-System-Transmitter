#pragma once
#include <Wire.h>
#include <Adafruit_INA219.h>

extern Adafruit_INA219 ina219;

void sensorsInit();
void sensorsUpdate(uint16_t &voltage, uint16_t &current);