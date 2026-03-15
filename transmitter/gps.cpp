#include "gps.h"

static TinyGPSPlus gps;
static SoftwareSerial ss(RX_PIN, TX_PIN);

void gpsInit() {
    ss.begin(GPS_BAUD);
}
void gpsLoop() {
    while (ss.available() > 0) {
        gps.encode(ss.read());
    }
}
TinyGPSPlus gpsGet() {
    return gps;
}
