// // #include "gui.h"
// // #include <Arduino.h>

// // #include "gps.h"
// // #include "imu.h"
// // #include "sensor.h"

// // #include <TinyGPS++.h> 

// // // forward declarations
// // void sendMessage(byte code);
// // void updateDataUI();
// // void gpsLoop();

// // lv_obj_t* gps_label;
// // lv_obj_t* lux_label;
// // lv_obj_t* dc_label;
// // lv_obj_t* imu_label;

// // Arduino_H7_Video Display(800, 480, GigaDisplayShield);
// // Arduino_GigaDisplayTouch Touch;

// // static void msg_btn_event_cb(lv_event_t * e) {
// //   const char * msg = (const char *)lv_event_get_user_data(e);

// //   Serial.print("Button pressed: ");
// //   Serial.println(msg);

// //   if(strcmp(msg,"CALLING A TOW")==0) sendMessage(1);
// //   if(strcmp(msg,"STEERING PROBLEMS")==0) sendMessage(2);
// //   if(strcmp(msg,"THROTTLE NOT WORKING")==0) sendMessage(3);
// //   if(strcmp(msg,"LEAK IN THE BOAT")==0) sendMessage(4);
// // }

// // // button helper
// // lv_obj_t* create_msg_button(lv_obj_t* parent, const char* text) {
// //   lv_obj_t* btn = lv_btn_create(parent);
// //   lv_obj_set_size(btn, 260, 60);

// //   lv_obj_set_style_bg_color(btn, lv_color_hex(0x1FAF8B), 0);
// //   lv_obj_set_style_radius(btn, 12, 0);

// //   lv_obj_add_event_cb(btn, msg_btn_event_cb, LV_EVENT_CLICKED, (void*)text);

// //   lv_obj_t* label = lv_label_create(btn);
// //   lv_label_set_text(label, text);
// //   lv_obj_center(label);

// //   return btn;
// // }

// // static void setupUI() {
// //   lv_obj_t* screen = lv_scr_act();

// //   lv_obj_t* container = lv_obj_create(screen);
// //   lv_obj_set_size(container, 760, 440);
// //   lv_obj_center(container);
// //   lv_obj_set_style_pad_all(container, 16, 0);

// //   static lv_coord_t col_dsc[] = {360, 360, LV_GRID_TEMPLATE_LAST};
// //   static lv_coord_t row_dsc[] = {60, LV_GRID_FR(1), LV_GRID_TEMPLATE_LAST};

// //   lv_obj_set_layout(container, LV_LAYOUT_GRID);
// //   lv_obj_set_grid_dsc_array(container, col_dsc, row_dsc);

// //   lv_obj_t* title = lv_label_create(container);
// //   lv_label_set_text(title, "SOLAR BOAT TRANSCEIVER - TRANSMITTER");

// //   lv_obj_set_grid_cell(title, LV_GRID_ALIGN_CENTER, 0, 2, LV_GRID_ALIGN_CENTER, 0, 1);

// //   lv_obj_set_style_text_color(title, lv_color_hex(0x1FAF8B), 0);
// //   lv_obj_set_style_text_font(title, &lv_font_montserrat_14, 0);
// //   lv_obj_set_style_text_letter_space(title, 4, 0);
// //   lv_obj_set_style_text_align(title, LV_TEXT_ALIGN_CENTER, 0);

// //   lv_obj_t* left = lv_obj_create(container);

// //   lv_obj_set_grid_cell(left, LV_GRID_ALIGN_STRETCH, 0, 1, LV_GRID_ALIGN_STRETCH, 1, 1);

// //   lv_obj_set_style_pad_all(left, 8, 0);
// //   lv_obj_set_flex_flow(left, LV_FLEX_FLOW_COLUMN);
// //   lv_obj_set_flex_align(left, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);

// //   lv_obj_t* subtitle = lv_label_create(left);
// //   lv_label_set_text(subtitle, "SEND MESSAGE:");
// //   lv_obj_set_style_text_font(subtitle, &lv_font_montserrat_14, 0);
// //   lv_obj_set_style_pad_bottom(subtitle, 12, 0);

// //   create_msg_button(left, "CALLING A TOW");
// //   create_msg_button(left, "STEERING PROBLEMS");
// //   create_msg_button(left, "THROTTLE NOT WORKING");
// //   create_msg_button(left, "LEAK IN THE BOAT");

// //   // lv_obj_t* data_label = lv_label_create(right);
// //   // lv_label_set_text(data_label, "Radio Ready");
// //   // lv_obj_set_style_text_font(data_label, &lv_font_montserrat_14, 0);
// //   // lv_obj_center(data_label);

// //   lv_obj_t* right = lv_obj_create(container);
// //   lv_obj_set_grid_cell(right, LV_GRID_ALIGN_STRETCH, 1, 1, LV_GRID_ALIGN_STRETCH, 1, 1);

// //   lv_obj_set_style_bg_color(right, lv_color_hex(0xF2D86B), 0);
// //   lv_obj_set_style_radius(right, 12, 0);
// //   lv_obj_set_style_pad_all(right, 10, 0);

// //   lv_obj_set_flex_flow(right, LV_FLEX_FLOW_COLUMN);
// //   lv_obj_set_flex_align(right, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_START);

// //   gps_label = lv_label_create(right);
// //   lv_label_set_text(gps_label, "GPS: --");

// //   lux_label = lv_label_create(right);
// //   lv_label_set_text(lux_label, "Lux: --");

// //   dc_label = lv_label_create(right);
// //   lv_label_set_text(dc_label, "DC: --");

// //   imu_label = lv_label_create(right);
// //   lv_label_set_text(imu_label, "IMU: --");
// // }

// // void display_setup() {
// //   delay(3000);

// //   // Serial.begin(9600);
// //   gpsInit(); 
  
// //   Display.begin();
// //   Touch.begin();
// //   lv_init();

// //   setupUI();
// // }

// // void display_loop() {
// //   gpsLoop();
// //   updateDataUI(); 
// //   lv_timer_handler();
// // }

// // void updateDataUI() {

// //   TinyGPSPlus gps = gpsGet();

// //   if (gps.location.isValid()) {
// //     char buf[64];
// //     snprintf(buf, sizeof(buf), "GPS: %.5f, %.5f",
// //              gps.location.lat(), gps.location.lng());
// //     lv_label_set_text(gps_label, buf);
// //   } else {
// //     lv_label_set_text(gps_label, "GPS: INVALID");
// //   }

// //   uint16_t voltage, current, lux;
// //     sensorsUpdate(voltage, current, lux);

// //   char dc_buf[64];
// //   snprintf(dc_buf, sizeof(dc_buf), "DC: %dmV | %dmA", voltage, current);
// //   lv_label_set_text(dc_label, dc_buf);

// //   char lux_buf[32];
// //   snprintf(lux_buf, sizeof(lux_buf), "Lux: %d lx", lux);
// //   lv_label_set_text(lux_label, lux_buf);

// //   imuUpdate();

// //   char imu_buf[64];
// //   snprintf(imu_buf, sizeof(imu_buf), "IMU: %.1f° %s",
// //            getHeading(), getCompassDirection());
// //   lv_label_set_text(imu_label, imu_buf);
// // }

// #include "gui.h"
// #include <Arduino.h>

// #include "gps.h"
// #include "imu.h"
// #include "sensor.h"
// #include <TinyGPS++.h>

// // forward declarations
// void sendMessage(byte code);
// void updateDataUI();

// lv_obj_t* gps_label;
// lv_obj_t* lux_label;
// lv_obj_t* dc_label;
// lv_obj_t* imu_label;

// Arduino_H7_Video Display(800, 480, GigaDisplayShield);
// Arduino_GigaDisplayTouch Touch;

// static void msg_btn_event_cb(lv_event_t * e) {
//   const char * msg = (const char *)lv_event_get_user_data(e);

//   Serial.print("Button pressed: ");
//   Serial.println(msg);

//   if(strcmp(msg,"CALLING A TOW")==0) sendMessage(1);
//   if(strcmp(msg,"STEERING PROBLEMS")==0) sendMessage(2);
//   if(strcmp(msg,"THROTTLE NOT WORKING")==0) sendMessage(3);
//   if(strcmp(msg,"LEAK IN THE BOAT")==0) sendMessage(4);
// }

// lv_obj_t* create_msg_button(lv_obj_t* parent, const char* text) {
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

// static void setupUI() {
//   lv_obj_t* screen = lv_scr_act();

//   lv_obj_t* container = lv_obj_create(screen);
//   lv_obj_set_size(container, 760, 440);
//   lv_obj_center(container);
//   lv_obj_set_style_pad_all(container, 16, 0);

//   static lv_coord_t col_dsc[] = {360, 360, LV_GRID_TEMPLATE_LAST};
//   static lv_coord_t row_dsc[] = {60, LV_GRID_FR(1), LV_GRID_TEMPLATE_LAST};

//   lv_obj_set_layout(container, LV_LAYOUT_GRID);
//   lv_obj_set_grid_dsc_array(container, col_dsc, row_dsc);

//   lv_obj_t* title = lv_label_create(container);
//   lv_label_set_text(title, "SOLAR BOAT TRANSCEIVER - TRANSMITTER");

//   lv_obj_set_grid_cell(title, LV_GRID_ALIGN_CENTER, 0, 2, LV_GRID_ALIGN_CENTER, 0, 1);

//   lv_obj_set_style_text_color(title, lv_color_hex(0x1FAF8B), 0);

//   lv_obj_t* left = lv_obj_create(container);
//   lv_obj_set_grid_cell(left, LV_GRID_ALIGN_STRETCH, 0, 1, LV_GRID_ALIGN_STRETCH, 1, 1);

//   lv_obj_set_flex_flow(left, LV_FLEX_FLOW_COLUMN);

//   create_msg_button(left, "CALLING A TOW");
//   create_msg_button(left, "STEERING PROBLEMS");
//   create_msg_button(left, "THROTTLE NOT WORKING");
//   create_msg_button(left, "LEAK IN THE BOAT");

//   lv_obj_t* right = lv_obj_create(container);
//   lv_obj_set_grid_cell(right, LV_GRID_ALIGN_STRETCH, 1, 1, LV_GRID_ALIGN_STRETCH, 1, 1);

//   lv_obj_set_flex_flow(right, LV_FLEX_FLOW_COLUMN);

//   gps_label = lv_label_create(right);
//   lux_label = lv_label_create(right);
//   dc_label = lv_label_create(right);
//   imu_label = lv_label_create(right);
// }

// void display_setup() {
//   Display.begin();
//   Touch.begin();
//   lv_init();
//   setupUI();
// }

// void display_loop() {
//   updateDataUI();
//   lv_timer_handler();
// }

// void updateDataUI() {
//   TinyGPSPlus gps = gpsGet();

//   if (gps.location.isValid()) {
//     char buf[64];
//     snprintf(buf, sizeof(buf), "GPS: %.5f, %.5f",
//              gps.location.lat(), gps.location.lng());
//     lv_label_set_text(gps_label, buf);
//   }

//   uint16_t voltage, current, lux;
//   sensorsUpdate(voltage, current, lux);

//   char dc_buf[64];
//   snprintf(dc_buf, sizeof(dc_buf), "DC: %dmV | %dmA", voltage, current);
//   lv_label_set_text(dc_label, dc_buf);

//   char lux_buf[32];
//   snprintf(lux_buf, sizeof(lux_buf), "Lux: %d", lux);
//   lv_label_set_text(lux_label, lux_buf);

//   char imu_buf[64];
//   snprintf(imu_buf, sizeof(imu_buf), "IMU: %.1f°", getHeading());
//   lv_label_set_text(imu_label, imu_buf);
// }