#include "gui.h"
#include "radio.h"
#include "imu.h"
#include "gps.h"
#include "sensor.h"

#include <TinyGPS++.h>

Telemetry packet;

#define SEND_INTERVAL 500
unsigned long lastSendTime = 0;

void packagePacket() {
  packet.type = 100;
  packet.data2 = 'A';

  TinyGPSPlus gps = gpsGet();

  if (gps.location.isValid()) {
    packet.lat = gps.location.lat();
    packet.lng = gps.location.lng();
  } else {
    packet.lat = 0;
    packet.lng = 0;
  }

  if (gps.speed.isValid()) {
    packet.speed = gps.speed.kmph();
  } else {
    packet.speed = 0;
  }

  if (gps.course.isValid()) {
    packet.course = gps.course.deg();
  } else {
    packet.course = 0;
  }

  packet.heading = getHeading();

  packet.accelX = getAccelX();
  packet.accelY = getAccelY();
  packet.accelZ = getAccelZ();

  packet.gyroX = getGyroX();
  packet.gyroY = getGyroY();
  packet.gyroZ = getGyroZ();

  sensorsUpdate(packet.voltage, packet.current, packet.lux);
}

void sendPacket() {
  Serial.println("Sending telemetry packet");

  for (int i = 0; i < 5; i++) {
    radioSend(packet);
    delay(10);
  }
}

void setup() {
  Serial.begin(115200);
  while (!Serial);

  Serial.println("Starting display...");
  display_setup();

  Serial.println("Starting radio...");
  radioInit();

  Serial.println("Starting IMU...");
  imuInit();

  Serial.println("Starting GPS...");
  gpsInit();

  Serial.println("Starting sensors...");
  sensorsInit();

  Serial.println("Setup complete.");
}

void loop() {
  gpsLoop();
  imuUpdate();

  display_loop();
  radioSendHeartbeat();

  unsigned long now = millis();

  if (now - lastSendTime >= SEND_INTERVAL) {
    lastSendTime = now;

    packagePacket();
    sendPacket();
  }

  delay(5);
}