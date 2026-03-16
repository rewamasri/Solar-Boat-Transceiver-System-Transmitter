#pragma once
#include <Wire.h>
#include <Adafruit_INA219.h>
#include <BH1750.h>

extern Adafruit_INA219 ina219;
extern BH1750 lightMeter;

void sensorsInit();
void sensorsUpdate(uint32_t &voltage, uint16_t &current, uint16_t &lux);