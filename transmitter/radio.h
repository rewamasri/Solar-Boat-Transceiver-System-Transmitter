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
    uint8_t  type;          // 1
    char     data2;         // 1
    int32_t  lat;           // 4  (degrees * 1e6)
    int32_t  lng;           // 4  (degrees * 1e6)
    int16_t  speed;         // 2  (kmph * 10)
    int16_t  course;        // 2  (degrees * 10)
    int16_t  heading;       // 2  (degrees * 10)
    int16_t  accelX;        // 2  (m/s² * 100)
    int16_t  accelY;        // 2
    int16_t  accelZ;        // 2
    int16_t  gyroZ;         // 2
    uint16_t voltage;       // 2  (mV)
    uint16_t current;       // 2  (mA)
    uint16_t  lux;           // 2
} __attribute__((packed));   

void radioInit();
bool radioSend(Telemetry &packet);
void radioSendHeartbeat();

void sendMessage(byte code);

#endif