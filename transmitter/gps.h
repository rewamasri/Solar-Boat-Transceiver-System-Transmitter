#pragma once
#define GPS_H

#include <TinyGPS++.h>


#define GPS_SERIAL Serial2  // TX 18, RX 19
#define GPS_BAUD 9600

void gpsInit();
void gpsLoop();
TinyGPSPlus gpsGet();
void gpsPrint();

