#include "gps.h"

static TinyGPSPlus gps;

void gpsInit() {
    GPS_SERIAL.begin(GPS_BAUD);
    Serial.println("GPS module initialized!");
}
void gpsLoop() {
    while (GPS_SERIAL.available() > 0) {
        char c = GPS_SERIAL.read();
        gps.encode(c);
    }
    if (gps.location.isUpdated()) {
        gpsPrint();
    }
}
TinyGPSPlus gpsGet() {
    return gps;
}
void gpsPrint() {

    Serial.println(F("=== GPS Data ==="));

    Serial.print(F("Lat/Lng  : "));
    if (gps.location.isValid()) {
        Serial.print(gps.location.lat(), 6);
        Serial.print(F(", "));
        Serial.println(gps.location.lng(), 6);
    } else Serial.println(F("INVALID"));

    Serial.print(F("Speed    : "));
    if (gps.speed.isValid()) {
        Serial.print(gps.speed.kmph());
        Serial.println(F(" km/h"));
    } else Serial.println(F("INVALID"));

    Serial.print(F("Course   : "));
    if (gps.course.isValid()) {
        Serial.print(gps.course.deg());
        Serial.println(F("°"));
    } else Serial.println(F("INVALID"));

    Serial.print(F("Date     : "));
    if (gps.date.isValid()) {
        Serial.print(gps.date.year());
        Serial.print(F("-"));
        Serial.print(gps.date.month());
        Serial.print(F("-"));
        Serial.println(gps.date.day());
    } else Serial.println(F("INVALID"));

    Serial.print(F("Time     : "));
    if (gps.time.isValid()) {
        if (gps.time.hour() < 10) Serial.print(F("0"));
        Serial.print(gps.time.hour());
        Serial.print(F(":"));
        if (gps.time.minute() < 10) Serial.print(F("0"));
        Serial.print(gps.time.minute());
        Serial.print(F(":"));
        if (gps.time.second() < 10) Serial.print(F("0"));
        Serial.println(gps.time.second());
    } else Serial.println(F("INVALID"));

    Serial.print(F("Satellites  : "));
    if (gps.satellites.isValid())
        Serial.println(gps.satellites.value());
    else Serial.println(F("INVALID"));

    // Serial.print(F("HDOP     : "));
    // if (gps.hdop.isValid())
    //     Serial.println(gps.hdop.hdop());
    // else Serial.println(F("INVALID"));

    Serial.println(F("================"));
}
void gpsUpdatePacket(uint32_t &latitude, uint32_t &longitude, uint16_t &speed, uint16_t &course) {
    latitude = 0;
    longitude = 0;
    speed = 0;
    course = 0;
    if (gps.location.isValid()) {
        latitude = gps.location.lat();
        longitude = gps.location.lng();
    }
    if (gps.speed.isValid()) {
        speed = gps.speed.kmph();
    }
    if (gps.course.isValid()) {
        course = gps.course.deg();
    }
}