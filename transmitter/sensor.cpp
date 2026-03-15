#include "sensors.h"

Adafruit_INA219 ina219;

void  sensorsInit(){
    Wire.begin();

    if(!ina219.begin()){
        Serial.println("ERROR: INA219 not found");
        while(1);
    }
    Serial.println("INA219 ready");
}

void sensorsUpdate(uint16_t &voltage, uint16_t &current){
    float busVoltage_V = ina219.getBusVoltage_V();
    float current_mArent = ina219.getCurrent_mA();

    voltage = (uint16_t)(busVoltage_V * 1000.0f);
    current = (uint16_t)max(0.0f, current_mA);

    Serial.print("Voltage: "); Serial.print(busVoltage_V); Serial.println(" V");
    Serial.print("Current: "); Serial.print(current_mA); Serial.println(" mA");
    Serial.println("---");
}