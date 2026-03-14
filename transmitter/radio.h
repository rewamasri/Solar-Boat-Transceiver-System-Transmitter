#ifndef RADIO_H
#define RADIO_H

#include <SPI.h>
#include <RF24.h>
#include <nRF24L01.h>

#define CE_PIN 7
#define CSN_PIN 10
#define HEARTBEAT_INTERVAL 1000

extern bool radioReady;

struct Payload {
  byte data1;
  char data2;
};

extern Payload payload;

void radioInit();
bool radioSend(Payload &payload);
void radioSendHeartbeat();

// wrapper for GUI distress butter
void sendMessage(byte code);

#endif