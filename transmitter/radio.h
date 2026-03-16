#ifndef RADIO_H
#define RADIO_H

#include <SPI.h>
#include <RF24.h>
#include <nRF24L01.h>

#define CE_PIN 7
#define CSN_PIN 10
#define HEARTBEAT_INTERVAL 1000

extern bool radioReady;

struct Telemetry {
  uint8_t type;
  char data2;
  int32_t lat;
  int32_t lon;
  uint16_t speed;
  uint16_t course;
  int16_t roll;
  int16_t pitch;
  int16_t gyroZ;
  uint16_t voltage;
  uint16_t current;
  uint16_t lux;
};

void radioInit();
bool radioSend(Telemetry &packet);
void radioSendHeartbeat();

// wrapper for GUI distress butter
void sendMessage(byte code);

#endif