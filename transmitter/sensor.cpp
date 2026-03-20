#include "sensor.h"

Adafruit_INA219 ina219;
BH1750 lightMeter;

void  sensorsInit(){
    Wire.begin();

    if(!ina219.begin()){
        Serial.println("ERROR: INA219 not found");
        while(1);
    }
    Serial.println("INA219 ready");

    if (!lightMeter.begin(BH1750::CONTINUOUS_HIGH_RES_MODE)) {
        Serial.println("ERROR: BH1750 not found");
        while(1);
    }
    Serial.println("BH1750 ready");
}

void sensorsUpdate(uint16_t &voltage, uint16_t &current, uint16_t &lux){
    float busVoltage_V = ina219.getBusVoltage_V();
    float current_mA = ina219.getCurrent_mA();
    
    if (busVoltage_V < 1.0f) {
        voltage = 0;
        current = 0;
    } else {
        voltage = (uint16_t)(busVoltage_V * 1000.0f);
        current = (uint16_t)max(0.0f, current_mA);
    }


    // Serial.print("Voltage: "); Serial.print(busVoltage_V); Serial.println(" V");
    // Serial.print("Current: "); Serial.print(current_mA); Serial.println(" mA");
    // Serial.println("---");

    lux = (uint16_t)lightMeter.readLightLevel();
    // Serial.print("Lux: "); Serial.print(lux); Serial.println(" lx");
    // Serial.println("---");
}