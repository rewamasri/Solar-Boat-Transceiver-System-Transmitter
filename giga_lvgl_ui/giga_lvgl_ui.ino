#include "Arduino_H7_Video.h"
#include "Arduino_GigaDisplayTouch.h"
#include "lvgl.h"

Arduino_H7_Video Display(800, 480, GigaDisplayShield);
Arduino_GigaDisplayTouch Touch;

void setup() {
  delay(3000); 
  Display.begin();
  Touch.begin();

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
}
