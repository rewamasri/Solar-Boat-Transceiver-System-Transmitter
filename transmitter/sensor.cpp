#include "sensor.h"

Adafruit_INA219 ina219;
BH1750 lightMeter;

void  sensorsInit(){
    Wire.begin();

    // if(!ina219.begin()){
    //     Serial.println("ERROR: INA219 not found");
    //     while(1);
    // }
    // Serial.println("INA219 ready");

    if (!lightMeter.begin(BH1750::CONTINUOUS_HIGH_RES_MODE)) {
        // Serial.println("ERROR: BH1750 not found");
        while(1);
    }
    // Serial.println("BH1750 ready");
}

void sensorsUpdate(uint16_t &voltage, uint16_t &current, uint16_t &lux){
    float busVoltage_V = 0; //ina219.getBusVoltage_V(); TODO: find actual threshold value, using 12.0f temporarily
    float current_mA = 0; // ina219.getCurrent_mA();

    voltage = (uint16_t)(busVoltage_V * 1000.0f);
    current = (uint16_t)max(0.0f, current_mA);

    lux = (uint16_t)lightMeter.readLightLevel();
}