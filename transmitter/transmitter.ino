#include "gui.h"
#include "radio.h"
#include "imu.h"
#include "gps.h"

struct Telemetry {
  uint8_t type;

  //neo6m
  int32_t lat;
  int32_t lon;

  uint16_t speed;
  uint16_t course;

  //imu
  int16_t roll;
  int16_t pitch;

  int16_t gyroZ;

  //ina219
  uint16_t voltage;
  uint16_t current;

  //bh1750
  uint16_t lux;

};

Telemetry packet;

// function to combine the packet
void packagePacket() {
  packet.type = 2;

  // lat
  // long

  // speed
  // course degree

  // roll
  // pitch

  // gyroscope

  // voltage
  // current

  // lux
}

// function that calls to the sensors to send full data packets to the receiver
void sendPacket(byte code) {
  Payload payload;

  payload.data1 = code;
  payload.data2 = 'A';

  Serial.print("Sending message code: ");
  Serial.println(code);

  for(int i = 0; i < 5; i++) {
    radioSend(payload);    
    delay(10);
  }
}
void setup() {
  Serial.begin(115200);
  while(!Serial);

  display_setup();
  radioInit();
  imuInit();
  gpsInit();
}

void loop() {
  display_loop();
  radioSendHeartbeat();
  imuUpdate();
  // sendPacket();
  gpsLoop();
  delay(5);
}