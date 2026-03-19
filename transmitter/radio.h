// #ifndef RADIO_H
// #define RADIO_H

// #include <SPI.h>
// #include <RF24.h>
// #include <nRF24L01.h>

// #define CE_PIN 7
// #define CSN_PIN 10
// #define HEARTBEAT_INTERVAL 1000

// extern bool radioReady;

// struct Telemetry {
//   uint8_t type;
//   char data2;

//   int32_t lat;
//   int32_t lng;
//   int16_t speed;
//   int16_t course;

//   int16_t heading;

//   int16_t accelX, accelY, accelZ;
//   int16_t gyroZ;

//   uint16_t voltage;
//   uint16_t current;
//   uint16_t lux;
// };

// void radioInit();
// bool radioSend(Telemetry &packet);
// void radioSendHeartbeat();

// void sendMessage(byte code);

// #endif

#pragma once
#include <RF24.h>

#define CE_PIN 7
#define CSN_PIN 10
#define HEARTBEAT_INTERVAL 200

extern RF24 radio;

__attribute__((packed)) struct Telemetry {
  uint8_t type;
  char data2;

  int32_t lat;
  int32_t lng;

  int16_t speed;
  int16_t course;
  int16_t heading;

  int16_t accelX;
  int16_t accelY;
  int16_t accelZ;

  int16_t gyroZ;

  uint16_t voltage;
  uint16_t current;
  uint16_t lux;
};

void radioInit();
bool radioSend(Telemetry &packet);
bool radioAvailable();
void radioRead(Telemetry &packet);
void radioSendHeartbeat();