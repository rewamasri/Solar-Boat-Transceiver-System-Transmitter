#pragma once
#define GPS_H

#include <TinyGPS++.h>


#define GPS_SERIAL Serial2  // TX 18, RX 19
#define GPS_BAUD 9600

void gpsInit();
void gpsLoop();
TinyGPSPlus gpsGet();
void gpsUpdatePacket(uint32_t &latitude, uint32_t &longitude, uint16_t &speed, uint16_t &course);
void gpsPrint();

