#include "radio.h"

RF24 radio(CE_PIN, CSN_PIN);

const byte address[6] = "00001";

bool radioReady = false;
unsigned long lastSend = 0;

void radioInit() {
  SPI.begin();

  if (!radio.begin()) {
    Serial.println("Radio hardware not responding!");
    radioReady = false;
    return;
  }

  Serial.println("Radio initialized!");
  radioReady = true;

  Serial.print("Chip connected: ");
  Serial.println(radio.isChipConnected());

  radio.setChannel(115);
  radio.setAutoAck(true);
  radio.setRetries(3, 5);
  radio.setDataRate(RF24_250KBPS);
  radio.setPALevel(RF24_PA_MIN);

  radio.openReadingPipe(0, address);
  radio.openWritingPipe(address);
  radio.stopListening();
}

bool radioSend(Telemetry &packet) {
    if (!radioReady) return false;
    radio.write(&packet, sizeof(packet));
    Serial.println("Sent");
    return true;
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
        Telemetry packet = {};
        packet.type = 0;
        packet.data2 = 'H';
        radio.write(&packet, sizeof(packet));
        lastSend = millis();
        Serial.println("Heartbeat Sent");
    }
}