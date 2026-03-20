#include "gui.h"
#include "radio.h"
#include "imu.h"
#include "gps.h"
#include "sensor.h"

#include <TinyGPS++.h>

Telemetry packet;
Telemetry sensorDataComposite;

#define SEND_INTERVAL 500
unsigned long lastSendTime = 0;

void packagePacket() {
  packet.type = 100;
  packet.data2 = 'A';

  TinyGPSPlus gps = gpsGet();

  if (gps.location.isValid()) {
    packet.lat = gps.location.lat() * 1e6f;
    packet.lng = gps.location.lng() * 1e6f;
  } else {
    packet.lat = 0;
    packet.lng = 0;
  }

  if (gps.speed.isValid()) {
    packet.speed = gps.speed.kmph() * 10.0f;
  } else {
    packet.speed = 0;
  }

  if (gps.course.isValid()) {
    packet.course = gps.course.deg() * 10.0f;
  } else {
    packet.course = 0;
  }

  packet.heading = getHeading() * 10.0f;

  packet.accelX = getAccelX() * 100.0f;
  packet.accelY = getAccelY() * 100.0f;
  packet.accelZ = getAccelZ() * 100.0f;

  packet.gyroZ = getGyroZ() * 10.0f;

  uint16_t voltage, current, lux;
  sensorsUpdate(voltage, current, lux); // TODO: consider changing this sensorsUpdate() to where imuUpdate() and gpsUpdate() are
  packet.voltage = voltage;
  packet.current = current;
  packet.lux = lux;

  Serial.print("Packaged telemetry packet, size of packet: ");
  Serial.print(sizeof(packet));
  Serial.print("\n");

  sensorDataComposite = packet;
}

void sendPacket() {
  Serial.println("Sending telemetry packet...");

  // for (int i = 0; i < 5; i++) {
  //   radioSend(packet);
  //   delay(10);
  // }
  bool ok = radioSend(packet);
  if (ok) {
    Serial.println("Telemetry packet sent!");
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
  display_loop(sensorDataComposite);
  radioSendHeartbeat();

  unsigned long now = millis();

  if (now - lastSendTime >= SEND_INTERVAL) {
    lastSendTime = now;

    gpsUpdate();
    imuUpdate();
    packagePacket();
    sendPacket();
  }

  delay(5);
}