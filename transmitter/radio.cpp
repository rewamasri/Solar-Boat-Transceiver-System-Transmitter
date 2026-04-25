#include "radio.h"

RF24 radio(CE_PIN, CSN_PIN);

const byte address[6] = "00001";

bool radioReady = false;
unsigned long lastSend = 0;

void radioInit() {
  SPI.begin();

  if (!radio.begin()) {
    // Serial.println("Radio hardware not responding!");
    radioReady = false;
    return;
  }

  // Serial.println("Radio initialized!");
  radioReady = true;

  // Serial.print("Chip connected: ");
  // Serial.println(radio.isChipConnected());

  radio.setChannel(76);
  radio.setAutoAck(true);
  radio.setRetries(15, 15);
  radio.setDataRate(RF24_250KBPS);
  radio.setPALevel(RF24_PA_MAX);

  radio.printDetails();

  radio.openWritingPipe(address);
  radio.stopListening();
}

bool radioSend(Telemetry &packet) {
  if (!radioReady) return false;

  bool ok = radio.write(&packet, sizeof(packet));
  // if (ok) Serial.println("Send OK");
  // else Serial.println("Send failed");

  return ok;
}

void sendMessage(byte code) {
  Telemetry packet;

  packet.type = code;
  packet.data2 = 'A';

  radioSend(packet);
}

void radioSendHeartbeat() {
  if (!radioReady) return;

  if (millis() - lastSend > HEARTBEAT_INTERVAL) {
    Telemetry heartbeatPacket;
    heartbeatPacket.type = 0;
    heartbeatPacket.data2 = 'H';

    radio.write(&heartbeatPacket, sizeof(heartbeatPacket));
    // Serial.println("Heartbeat Sent");

    // need to get acks working
    // bool ok = radio.write(&payload, sizeof(payload));
    // if(ok) Serial.println("Heartbeat Sent OK");
    // else Serial.println("Heartbeat Failed");

    lastSend = millis();
  }
}