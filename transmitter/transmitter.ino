#include "gui.h"
#include "radio.h"
#include "imu.h"
#include "gps.h"
#include "sensors.h" 

Telemetry packet;

#define SEND_INTERVAL 5000 
unsigned long lastSendTime = 0;

// function to combine the packet
void packagePacket() {
  packet.type = 2;
  packet.data2 = 'A';

  package.lat = 0;
  package.lon = 1;
  // lat
  // long

  // speed
  // course degree
  package.speed = 2;
  package.course = 3;

  // roll
  // pitch
  package.roll = 4;
  package.pitch = 5;

  // gyroscope
  package.gyroZ = 6;

  // voltage
  // current
  sensorsUpdate(packet.voltage, packet.current, packet.lux); 

  // lux
}

// function that calls to the sensors to send full data packets to the receiver
void sendPacket() {

  Serial.print("Sending telemetry packet: ");

  for(int i = 0; i < 5; i++) {
    radioSend(packet);
    delay(10);
  }
}
void setup() {
  Serial.begin(115200);
  while(!Serial);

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
  display_loop();
  radioSendHeartbeat();
  imuUpdate();
  // sendPacket();
  gpsLoop();
  unsigned long now = millis();

  if (now - lastSendTime >= SEND_INTERVAL) {
    lastSendTime = now;
    packagePacket();          
    radioSendHeartbeat();
    sendPacket();  
  }
  delay(5);
}