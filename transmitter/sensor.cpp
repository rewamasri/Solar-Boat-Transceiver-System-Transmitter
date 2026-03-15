#include <Wire.h>
#include <Adafruit_INA219.h>

Adafruit_INA219 ina219;

void setup(){
    Serial.begin(115200);
    while(!Serial);
    Wire.begin();

    if(!ina219.begin()){
        Serial.println("ERROR: INA219 not found");
        while(1);
    }
    Serial.println("INA219 ready");
}

void loop(){
    float voltage = ina219.getBusVoltage_V();
    float current - ina219.getCurrent_mA();
    float power = ina219.getPower_mW();

    Serial.print("Voltage: "); Serial.print(voltage); Serial.println(" V");
    Serial.print("Current: "); Serial.print(current); Serial.println(" mA");
    Serial.print("Power:   "); Serial.print(power);   Serial.println(" mW");
    Serial.println("---");
    delay(500);
}