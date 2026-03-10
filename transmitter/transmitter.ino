#include "Arduino_H7_Video.h"
#include "Arduino_GigaDisplayTouch.h"
#include "lvgl.h"
#include "SPI.h" 
#include "RF24.h" 
#include "nRF24L01.h" 

#define CE_PIN 7
#define CSN_PIN 10
#define INTERVAL_MS_TRANSMISSION 250 

const byte address[] = "00001"; 

RF24 radio(CE_PIN, CSN_PIN); 
Arduino_H7_Video Display(800, 480, GigaDisplayShield);
Arduino_GigaDisplayTouch Touch;

struct Payload {
  byte data1;
  char data2;
};

Payload payload; 

/* ---------- Button callback ---------- */
static void msg_btn_event_cb(lv_event_t * e)
{
  const char * msg = (const char *)lv_event_get_user_data(e);
  Serial.print("Button pressed: ");
  Serial.println(msg);

  // TODO later:
  // send msg over NRF24 here
  payload.data1 = 1;
  payload.data2 = 'A';

  radio.write(&payload, sizeof(payload));
}

/* ---------- Helper to create green buttons ---------- */
lv_obj_t* create_msg_button(lv_obj_t* parent, const char* text)
{
  lv_obj_t* btn = lv_btn_create(parent);
  lv_obj_set_size(btn, 260, 60);

  lv_obj_set_style_bg_color(btn, lv_color_hex(0x1FAF8B), 0); // green
  lv_obj_set_style_radius(btn, 12, 0);

  lv_obj_add_event_cb(
    btn,
    msg_btn_event_cb,
    LV_EVENT_CLICKED,
    (void*)text
  );

  lv_obj_t* label = lv_label_create(btn);
  lv_label_set_text(label, text);
  lv_obj_center(label);

  return btn;
}

/* ---------- UI setup ---------- */
void setupUI()
{
  lv_obj_t* screen = lv_scr_act();

  /* ---------- Main container ---------- */
  lv_obj_t* container = lv_obj_create(screen);
  lv_obj_set_size(container, 760, 440);
  lv_obj_center(container);
  lv_obj_set_style_pad_all(container, 16, 0);

  /* ---------- Grid layout ---------- */
  static lv_coord_t col_dsc[] = {360, 360, LV_GRID_TEMPLATE_LAST};
  static lv_coord_t row_dsc[] = {60, LV_GRID_FR(1), LV_GRID_TEMPLATE_LAST};

  lv_obj_set_layout(container, LV_LAYOUT_GRID);
  lv_obj_set_grid_dsc_array(container, col_dsc, row_dsc);

  /* ================= TITLE ================= */
  lv_obj_t* title = lv_label_create(container);
  lv_label_set_text(title, "SOLAR BOAT TRANSCEIVER - TRANSMITTER");

  lv_obj_set_grid_cell(
    title,
    LV_GRID_ALIGN_CENTER, 0, 2,   // span both columns
    LV_GRID_ALIGN_CENTER, 0, 1
  );

  lv_obj_set_style_text_color(title, lv_color_hex(0x1FAF8B), 0);
	lv_obj_set_style_text_font(title, &lv_font_montserrat_14, 0);
  lv_obj_set_style_text_letter_space(title, 4, 0);
  lv_obj_set_style_text_align(title, LV_TEXT_ALIGN_CENTER, 0);

  /* ================= LEFT PANEL ================= */
  lv_obj_t* left = lv_obj_create(container);
  lv_obj_set_grid_cell(
    left,
    LV_GRID_ALIGN_STRETCH, 0, 1,
    LV_GRID_ALIGN_STRETCH, 1, 1
  );

  lv_obj_set_style_pad_all(left, 8, 0);
  lv_obj_set_flex_flow(left, LV_FLEX_FLOW_COLUMN);
  lv_obj_set_flex_align(
    left,
    LV_FLEX_ALIGN_START,
    LV_FLEX_ALIGN_CENTER,
    LV_FLEX_ALIGN_CENTER
  );

  /* Subtitle */
  lv_obj_t* subtitle = lv_label_create(left);
  lv_label_set_text(subtitle, "SEND MESSAGE:");
  lv_obj_set_style_text_font(subtitle, &lv_font_montserrat_14, 0);
  lv_obj_set_style_pad_bottom(subtitle, 12, 0);

  /* Buttons */
  create_msg_button(left, "CALLING A TOW");
  create_msg_button(left, "STEERING PROBLEMS");
  create_msg_button(left, "THROTTLE NOT WORKING");
  create_msg_button(left, "LEAK IN THE BOAT");

  /* ================= RIGHT PANEL ================= */
  lv_obj_t* right = lv_obj_create(container);
  lv_obj_set_grid_cell(
    right,
    LV_GRID_ALIGN_STRETCH, 1, 1,
    LV_GRID_ALIGN_STRETCH, 1, 1
  );

  lv_obj_set_style_bg_color(right, lv_color_hex(0xF2D86B), 0);
  lv_obj_set_style_radius(right, 12, 0);

  lv_obj_t* data_label = lv_label_create(right);
  lv_label_set_text(data_label, "data\nplaceholder");
  lv_obj_set_style_text_font(data_label, &lv_font_montserrat_14, 0);
  lv_obj_center(data_label);
}

void setup() {
  delay(3000); 
  Display.begin();
  Touch.begin();
	lv_init();
  setupUI(); 

  Serial.begin(115200); 
	SPI.begin();
  SPI.beginTransaction(SPISettings(10000000, MSBFIRST, SPI_MODE0));
	radio.begin(); 
  radio.setChannel(108);
	radio.printDetails();
	//Append ACK packet from the receiving radio back to the transmitting radio 
	radio.setAutoAck(false);
  radio.setRetries(0,0);
	//Set the transmission datarate 
	radio.setDataRate(RF24_250KBPS); //(RF24_250KBPS|RF24_1MBPS|RF24_2MBPS) 
	//Greater level = more consumption = longer distance 
	radio.setPALevel(RF24_PA_MAX); //(RF24_PA_MIN|RF24_PA_LOW|RF24_PA_HIGH|RF24_PA_MAX) 
	//Default value is the maximum 32 bytes 
	radio.setPayloadSize(sizeof(payload)); 
	//Act as transmitter 
	radio.openWritingPipe(address); 
	radio.stopListening(); 
}

void loop() {
  lv_timer_handler();
  delay(5);

  lv_timer_handler();
  delay(5);

  payload.data1 = 123;
  payload.data2 = 'A';

  bool result = radio.write(&payload, sizeof(payload));

  Serial.print("Sent packet -> ");
  Serial.println(result);

  if(result){
    Serial.println("Transmission successful");
  }
  else{
    Serial.println("Transmission attempted (no ACK)");
  }

  delay(1000);
  // for nRF24L01
  // payload.data1 = 123; 
	// payload.data2 = 'x'; 
	// radio.write(&payload, sizeof(payload)); 
	// Serial.print("Data1:"); 
	// Serial.println(payload.data1); 
	// Serial.print("Data2:"); 
	// Serial.println(payload.data2); 
	// Serial.println("Sent"); 
	// delay(INTERVAL_MS_TRANSMISSION); 
}
