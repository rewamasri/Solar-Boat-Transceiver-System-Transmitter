// #include "gui.h"
// #include "radio.h"
// #include "imu.h"
// #include "gps.h"
// #include "sensor.h"

// #include <TinyGPS++.h>

// Telemetry packet;

// #define SEND_INTERVAL 500
// unsigned long lastSendTime = 0;

// void packagePacket() {
//   packet.type = 100;
//   packet.data2 = 'A';

//   TinyGPSPlus gps = gpsGet();

//   if (gps.location.isValid()) {
//     packet.lat = gps.location.lat() * 1e6;
//     packet.lng = gps.location.lng() * 1e6;
//   } else {
//     packet.lat = 0;
//     packet.lng = 0;
//   }

//   if (gps.speed.isValid()) {
//     packet.speed = gps.speed.kmph() * 10;
//   } else {
//     packet.speed = 0;
//   }

//   if (gps.course.isValid()) {
//     packet.course = gps.course.deg() * 10;
//   } else {
//     packet.course = 0;
//   }

//   packet.heading = getHeading() * 10;

//   packet.accelX = getAccelX() * 100;
//   packet.accelY = getAccelY() * 100;
//   packet.accelZ = getAccelZ() * 100;

//   packet.gyroZ = getGyroZ() * 10;

//   uint16_t voltage, current, lux;
//   sensorsUpdate(voltage, current, lux);
//   packet.voltage = voltage;
//   packet.current = current;
//   packet.lux = lux;
//   Serial.print("Telemetry size: ");
//   Serial.println(sizeof(Telemetry));
// }

// void sendPacket() {
//   Serial.println("Sending telemetry packet");

//   for (int i = 0; i < 5; i++) {
//     radioSend(packet);
//     delay(10);
//   }
// }

// void setup() {
//   Serial.begin(115200);
//   while (!Serial);

//   Serial.println("Starting display...");
//   display_setup();

//   Serial.println("Starting radio...");
//   radioInit();

//   Serial.println("Starting IMU...");
//   imuInit();

//   Serial.println("Starting GPS...");
//   gpsInit();

//   Serial.println("Starting sensors...");
//   sensorsInit();

//   Serial.println("Setup complete.");
// }

// void loop() {
//   gpsLoop();
//   imuUpdate();

//   display_loop();
//   radioSendHeartbeat();

//   // delay(10000);
//   // unsigned long now = millis();
//   unsigned long now = millis();

//   if (now - lastSendTime >= SEND_INTERVAL) {
//     lastSendTime = now;

//     // packagePacket();
//     // sendPacket();
//   }

//   delay(5);
// }

// #include "Arduino_H7_Video.h"
// #include "Arduino_GigaDisplayTouch.h"
// #include "lvgl.h"
// #include "SPI.h"
// #include "RF24.h"
// #include "nRF24L01.h"

// #define CE_PIN 7
// #define CSN_PIN 10
// #define HEARTBEAT_INTERVAL 200

// unsigned long lastSend = 0;

// const byte address[] = "00001";

// RF24 radio(CE_PIN, CSN_PIN);

// Arduino_H7_Video Display(800, 480, GigaDisplayShield);
// Arduino_GigaDisplayTouch Touch;

// struct Payload {
//   byte data1;
//   char data2;
// };

// Payload payload;


// void sendMessage(byte code)
// {
//   payload.data1 = code;
//   payload.data2 = 'A';

//   Serial.print("Sending message code: ");
//   Serial.println(code);

//   for(int i = 0; i < 5; i++)   // send 5 packets
//   {
//     radio.write(&payload, sizeof(payload));
//     delay(10);
//   }
// }


// /* ---------- Button callback ---------- */
// static void msg_btn_event_cb(lv_event_t * e)
// {
//   const char * msg = (const char *)lv_event_get_user_data(e);

//   Serial.print("Button pressed: ");
//   Serial.println(msg);

//   if(strcmp(msg,"CALLING A TOW")==0) sendMessage(1);
//   if(strcmp(msg,"STEERING PROBLEMS")==0) sendMessage(2);
//   if(strcmp(msg,"THROTTLE NOT WORKING")==0) sendMessage(3);
//   if(strcmp(msg,"LEAK IN THE BOAT")==0) sendMessage(4);
// }


// /* ---------- Helper to create green buttons ---------- */
// lv_obj_t* create_msg_button(lv_obj_t* parent, const char* text)
// {
//   lv_obj_t* btn = lv_btn_create(parent);
//   lv_obj_set_size(btn, 260, 60);

//   lv_obj_set_style_bg_color(btn, lv_color_hex(0x1FAF8B), 0);
//   lv_obj_set_style_radius(btn, 12, 0);

//   lv_obj_add_event_cb(btn, msg_btn_event_cb, LV_EVENT_CLICKED, (void*)text);

//   lv_obj_t* label = lv_label_create(btn);
//   lv_label_set_text(label, text);
//   lv_obj_center(label);

//   return btn;
// }


// /* ---------- UI setup ---------- */
// void setupUI()
// {
//   lv_obj_t* screen = lv_scr_act();

//   lv_obj_t* container = lv_obj_create(screen);
//   lv_obj_set_size(container, 760, 440);
//   lv_obj_center(container);
//   lv_obj_set_style_pad_all(container, 16, 0);

//   static lv_coord_t col_dsc[] = {360, 360, LV_GRID_TEMPLATE_LAST};
//   static lv_coord_t row_dsc[] = {60, LV_GRID_FR(1), LV_GRID_TEMPLATE_LAST};

//   lv_obj_set_layout(container, LV_LAYOUT_GRID);
//   lv_obj_set_grid_dsc_array(container, col_dsc, row_dsc);

//   /* ---------- TITLE ---------- */
//   lv_obj_t* title = lv_label_create(container);
//   lv_label_set_text(title, "SOLAR BOAT TRANSCEIVER - TRANSMITTER");

//   lv_obj_set_grid_cell(
//     title,
//     LV_GRID_ALIGN_CENTER, 0, 2,
//     LV_GRID_ALIGN_CENTER, 0, 1
//   );

//   lv_obj_set_style_text_color(title, lv_color_hex(0x1FAF8B), 0);
//   lv_obj_set_style_text_font(title, &lv_font_montserrat_14, 0);
//   lv_obj_set_style_text_letter_space(title, 4, 0);
//   lv_obj_set_style_text_align(title, LV_TEXT_ALIGN_CENTER, 0);

//   /* ---------- LEFT PANEL ---------- */
//   lv_obj_t* left = lv_obj_create(container);
//   lv_obj_set_grid_cell(
//     left,
//     LV_GRID_ALIGN_STRETCH, 0, 1,
//     LV_GRID_ALIGN_STRETCH, 1, 1
//   );

//   lv_obj_set_style_pad_all(left, 8, 0);
//   lv_obj_set_flex_flow(left, LV_FLEX_FLOW_COLUMN);
//   lv_obj_set_flex_align(left,
//                         LV_FLEX_ALIGN_START,
//                         LV_FLEX_ALIGN_CENTER,
//                         LV_FLEX_ALIGN_CENTER);

//   lv_obj_t* subtitle = lv_label_create(left);
//   lv_label_set_text(subtitle, "SEND MESSAGE:");
//   lv_obj_set_style_text_font(subtitle, &lv_font_montserrat_14, 0);
//   lv_obj_set_style_pad_bottom(subtitle, 12, 0);

//   create_msg_button(left, "CALLING A TOW");
//   create_msg_button(left, "STEERING PROBLEMS");
//   create_msg_button(left, "THROTTLE NOT WORKING");
//   create_msg_button(left, "LEAK IN THE BOAT");

//   /* ---------- RIGHT PANEL ---------- */
//   lv_obj_t* right = lv_obj_create(container);
//   lv_obj_set_grid_cell(
//     right,
//     LV_GRID_ALIGN_STRETCH, 1, 1,
//     LV_GRID_ALIGN_STRETCH, 1, 1
//   );

//   lv_obj_set_style_bg_color(right, lv_color_hex(0xF2D86B), 0);
//   lv_obj_set_style_radius(right, 12, 0);

//   lv_obj_t* data_label = lv_label_create(right);
//   lv_label_set_text(data_label, "Radio Ready");
//   lv_obj_set_style_text_font(data_label, &lv_font_montserrat_14, 0);
//   lv_obj_center(data_label);
// }


// /* ---------- Setup ---------- */
// void setup()
// {
//   delay(3000);

//   Display.begin();
//   Touch.begin();
//   lv_init();

//   setupUI();

//   Serial.begin(115200);
//   SPI.begin();

//   if (!radio.begin()) {
//     Serial.println("Radio hardware not responding!");
//   } else {
//     Serial.println("Radio initialized!");
//   }

//   radio.setChannel(108);
//   radio.setAutoAck(true);
//   radio.setRetries(3,5);     // telemetry style
//   radio.setDataRate(RF24_250KBPS);
//   radio.setPALevel(RF24_PA_MAX);

//   radio.openWritingPipe(address);
//   radio.stopListening();
// }


// /* ---------- Loop ---------- */
// void loop()
// {
//   lv_timer_handler();
//   delay(5);

//     if(millis() - lastSend > HEARTBEAT_INTERVAL)
//   {
//     payload.data1 = 0;   // 0 = heartbeat
//     payload.data2 = 'H';

//     for(int i=0;i<3;i++){
//         radio.write(&payload,sizeof(payload));
//     }
//     Serial.println("Heartbeat");

//     lastSend = millis();
//   }
// }

// #include "radio.h"
// #include "gui.h"
// #include "imu.h"
// #include "gps.h"
// #include "sensor.h"
// #include <TinyGPS++.h>

// Telemetry packet;

// unsigned long lastSendTime = 0;
// #define SEND_INTERVAL 500

// void sendMessage(byte code)
// {
//   Telemetry msg = {};
//   msg.type = code;
//   msg.data2 = 'A';

//   Serial.print("Sending message: ");
//   Serial.println(code);

//   radioSend(msg);
// }

// void packagePacket() {
//   packet = {};

//   packet.type = 100;
//   packet.data2 = 'T';

//   TinyGPSPlus gps = gpsGet();

//   if (gps.location.isValid()) {
//     packet.lat = gps.location.lat() * 1e6;
//     packet.lng = gps.location.lng() * 1e6;
//   }

//   if (gps.speed.isValid()) {
//     packet.speed = gps.speed.kmph() * 10;
//   }

//   if (gps.course.isValid()) {
//     packet.course = gps.course.deg() * 10;
//   }

//   packet.heading = getHeading() * 10;

//   packet.accelX = getAccelX() * 100;
//   packet.accelY = getAccelY() * 100;
//   packet.accelZ = getAccelZ() * 100;

//   packet.gyroZ = getGyroZ() * 10;

//   uint16_t voltage, current, lux;
//   sensorsUpdate(voltage, current, lux);

//   packet.voltage = voltage;
//   packet.current = current;
//   packet.lux = lux;
// }

// void setup() {
//   Serial.begin(115200);
//   delay(1000);

//   Serial.println("Starting display...");
//   display_setup();

//   Serial.println("Starting radio...");
//   radioInit();

//   Serial.println("Starting IMU...");
//   imuInit();

//   Serial.println("Starting GPS...");
//   gpsInit();

//   Serial.println("Starting sensors...");
//   sensorsInit();

//   Serial.print("Telemetry size: ");
//   Serial.println(sizeof(Telemetry));
// }

// void loop() {
//   display_loop();     // GUI + GPS updates
//   imuUpdate();        // IMU refresh
//   radioSendHeartbeat();

//   unsigned long now = millis();

//   if (now - lastSendTime >= SEND_INTERVAL) {
//     lastSendTime = now;

//     packagePacket();

//     Serial.println("Sending telemetry...");
//     radioSend(packet);
//   }

//   delay(5);
// }
#include "radio.h"

Telemetry packet;

unsigned long lastSendTime = 0;
#define SEND_INTERVAL 500

void setup() {
  Serial.begin(115200);
  delay(1000);

  Serial.println("Starting radio...");
  radioInit();

  Serial.print("Telemetry size: ");
  Serial.println(sizeof(Telemetry)); // MUST BE ≤32
}

void packagePacket() {
  packet = {};

  packet.type = 100;
  packet.data2 = 'T';

  // FAKE DATA (replace with real sensors later)
  packet.lat = 334567890;
  packet.lng = -117123456;

  packet.speed = 120;
  packet.course = 900;
  packet.heading = 850;

  packet.accelX = 10;
  packet.accelY = 5;
  packet.accelZ = 98;

  packet.gyroZ = 12;

  packet.voltage = 12000;
  packet.current = 500;
  packet.lux = 300;
}

void loop() {
  radioSendHeartbeat();

  unsigned long now = millis();

  if (now - lastSendTime >= SEND_INTERVAL) {
    lastSendTime = now;

    packagePacket();

    Serial.println("Sending telemetry...");
    radioSend(packet);
  }

  delay(5);
}