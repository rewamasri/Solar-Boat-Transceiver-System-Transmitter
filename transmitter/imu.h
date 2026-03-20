#ifndef IMU_H
#define IMU_H

#include <Arduino.h>
#include "Arduino_BMI270_BMM150.h"
#include "radio.h"

void imuInit();

// updates accelerometer gyroscope and magnetometer values
void imuUpdate();

// returns accelerometer values for boat tilt
float getAccelX();
float getAccelY();
float getAccelZ();

// returns gyroscope values for boat turns
float getGyroX();
float getGyroY();
float getGyroZ();

// returns compass heading in degrees
float getHeading();

// returns compass direction
const char* getCompassDirection();
const char* getCompassDirection(const Telemetry& sensorData);
const char* deriveCardinalityFromHeading(float headingIn);

#endif