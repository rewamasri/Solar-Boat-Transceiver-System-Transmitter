// #include "imu.h"

// BoschSensorClass imu(Wire1);

// // accelerometer (G's)
// float accelX = 0;
// float accelY = 0;
// float accelZ = 0;

// // gyroscope (degrees/sec)
// float gyroX = 0;
// float gyroY = 0;
// float gyroZ = 0;

// // heading (degrees)
// float heading = 0;

// // time tracking
// unsigned long lastTime = 0;

// void imuInit() {
//   Wire1.begin();
//   delay(100);

//   if (!imu.begin()) {
//     Serial.println("IMU initialization failed!");
//     while (1);
//   }

//   lastTime = millis();

//   Serial.println("IMU ready (gyro heading mode)");
// }

// void imuUpdate() {
//   unsigned long now = millis();
//   float dt = (now - lastTime) / 1000.0f;
//   lastTime = now;

//   if (imu.gyroscopeAvailable()) {
//     imu.readGyroscope(gyroX, gyroY, gyroZ);

//     heading += gyroZ * dt;

//     if (heading < 0) heading += 360;
//     if (heading >= 360) heading -= 360;
//   }

//   if (imu.accelerationAvailable()) {
//     imu.readAcceleration(accelX, accelY, accelZ);
//   }
// }

// float getAccelX() { return accelX; }
// float getAccelY() { return accelY; }
// float getAccelZ() { return accelZ; }

// float getGyroX() { return gyroX; }
// float getGyroY() { return gyroY; }
// float getGyroZ() { return gyroZ; }

// float getHeading() { return heading; }

// const char* getCompassDirection() {
//   if (heading >= 337.5 || heading < 22.5) return "N";
//   if (heading < 67.5) return "NE";
//   if (heading < 112.5) return "E";
//   if (heading < 157.5) return "SE";
//   if (heading < 202.5) return "S";
//   if (heading < 247.5) return "SW";
//   if (heading < 292.5) return "W";
//   if (heading < 337.5) return "NW";
//   return "N";
// }