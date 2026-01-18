#include "Arduino_H7_Video.h"
#include "Arduino_GigaDisplayTouch.h"
#include "lvgl.h"
#include "SPI.h" 
#include "RF24.h" 
#include "nRF24L01.h" 

#define CE_PIN 7
#define CSN_PIN 10
#define INTERVAL_MS_TRANSMISSION 250 

extern SPIClass SPI5;
const byte address[6] = "00001"; 

RF24 radio(CE_PIN, CSN_PIN); 
Arduino_H7_Video Display(800, 480, GigaDisplayShield);
Arduino_GigaDisplayTouch Touch;

struct payload { 
	 byte data1; 
	 char data2; 
}; 
payload payload; 

void setup() {
  delay(3000); 
  Display.begin();
  Touch.begin();
  Serial.begin(115200); 
	SPI5.begin();
	radio.begin(&SPI5); 
	radio.printDetails();
	//Append ACK packet from the receiving radio back to the transmitting radio 
	radio.setAutoAck(true);
	//Set the transmission datarate 
	radio.setDataRate(RF24_250KBPS); //(RF24_250KBPS|RF24_1MBPS|RF24_2MBPS) 
	//Greater level = more consumption = longer distance 
	radio.setPALevel(RF24_PA_MAX); //(RF24_PA_MIN|RF24_PA_LOW|RF24_PA_HIGH|RF24_PA_MAX) 
	//Default value is the maximum 32 bytes 
	radio.setPayloadSize(sizeof(payload)); 
	//Act as transmitter 
	radio.openWritingPipe(address); 
	radio.stopListening(); 

  // Create a screen
  lv_obj_t* screen = lv_obj_create(lv_scr_act());
  lv_obj_set_size(screen, Display.width(), Display.height());

  // Create a button
  lv_obj_t* btn = lv_btn_create(screen);
  lv_obj_set_size(btn, 200, 80);
  lv_obj_center(btn);

  lv_obj_t* label = lv_label_create(btn);
  lv_label_set_text(label, "Hello LVGL");
  lv_obj_center(label);
}

void loop() {
  lv_timer_handler();
  delay(5);

  // for nRF24L01
  payload.data1 = 123; 
	payload.data2 = 'x'; 
	radio.write(&payload, sizeof(payload)); 
	Serial.print("Data1:"); 
	Serial.println(payload.data1); 
	Serial.print("Data2:"); 
	Serial.println(payload.data2); 
	Serial.println("Sent"); 
	delay(INTERVAL_MS_TRANSMISSION); 
}
