#ifndef GPS_H
#define GPS_H

#include <TinyGPS++.h>

#define GPS_SERIAL Serial2
#define GPS_BAUD 9600

void gpsInit();
void gpsUpdate();
TinyGPSPlus gpsGet();
void gpsPrint();

#endif