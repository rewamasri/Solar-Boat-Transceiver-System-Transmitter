#include "imu.h"

BoschSensorClass imu(Wire1);


// accelerometer (G's)
float accelX = 0;
float accelY = 0;
float accelZ = 0;

// gyroscope (degrees/sec)
float gyroX = 0;
float gyroY = 0;
float gyroZ = 0;

// magnetometer
float magX = 0;
float magY = 0;
float magZ = 0;

float heading = 0;

void imuInit() {
  if(!imu.begin()) {
    Serial.println("IMU initialization failed!");
    while(1);
  }

  Serial.println("IMU ready");
}

void imuUpdate() {
  if(imu.accelerationAvailable()) 
    imu.readAcceleration(accelX, accelY, accelZ);

  if(imu.gyroscopeAvailable())
    imu.readGyroscope(gyroX, gyroY, gyroZ);

  if(imu.magneticFieldAvailable()) {
    imu.readMagneticField(magX, magY, magZ);

    heading = atan2(magY, magX) * 57.2958;

    if(heading < 0)
      heading += 360;
  }
}

float getAccelX() {
  return accelX;
}

float getAccelY() {
  return accelY;
}

float getAccelZ() {
  return accelZ;
}

float getGyroX() {
  return gyroX;
}

float getGyroY() {
  return gyroY;
}

float getGyroZ() {
  return gyroZ;
}

float getHeading() {
  return heading;
}

const char* getCompassDirection() {
  if(heading >= 337.5 || heading < 22.5) return "N";
  if(heading < 67.5) return "NE";
  if(heading < 112.5) return "E";
  if(heading < 157.5) return "SE";
  if(heading < 202.5) return "S";
  if(heading < 247.5) return "SW";
  if(heading < 292.5) return "W";
  if(heading < 337.5) return "NW";

  return "N";
}