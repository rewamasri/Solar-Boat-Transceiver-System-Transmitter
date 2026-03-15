#pragma once
#define GPS_H

#include <TinyGPS++.h>
#include <SoftwareSerial.h>

#define TX_PIN 18
#define RX_PIN 19
#define GPS_BAUD 9600



void gpsInit();
void gpsLoop();
TinyGPSPlus gpsGet();

