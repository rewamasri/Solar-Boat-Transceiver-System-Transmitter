#ifndef GUI_H
#define GUI_H

#include "Arduino_H7_Video.h"
#include "Arduino_GigaDisplayTouch.h"
#include "lvgl.h"
#include "radio.h"

void display_setup();
void display_loop(const Telemetry& sensorData);
void updateDataUI(const Telemetry& sensorData);

lv_obj_t* create_msg_button(lv_obj_t* parent, const char* text);

#endif