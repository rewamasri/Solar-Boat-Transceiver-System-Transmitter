/*

!!! VCC min 2.7, max 3.6V
TX: 18
RX: 19

void gpsInit()
void gpsLoop()

gps getGps()
*/
#pragma once
#define GPS_H

#include <TinyGPS++.h>
#include <SoftwareSerial.h>

#define TX_PIN 18
#define RX_PIN 19

void gpsInit();
void gpsLoop();
TinyGPSPlus gpsGet();

