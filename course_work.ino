#include <Arduino.h>
#include "soc/rtc.h"
#include "HX711.h"
#include "lvgl.h"
#include <TFT_eSPI.h>
#include "ui.h"
#include <ESP32Servo.h>
#include "scale.h"
// HX711 circuit wiring
// const int LOADCELL_DOUT_PIN = 16;
// const int LOADCELL_SCK_PIN = 4;

unsigned long lastTickMillis = 0;

// HX711 scale;
Servo myServo;  // Create a Servo object

#define BTN_1 14
#define BTN_2 8
#define CONFIRM_BTN 21
int scaleMaxWeight = 1000;
int scaleIncrement = 100;
int currentStateButton1;      // the current reading from the input pin
int lastStateButton1 = HIGH;  // the previous state from the input pin
int currentScreenIndex = 0;
int currentStateButton2;      // the current reading from the input pin
int lastStateButton2 = HIGH;  // the previous state from the input pin
bool scaleZeroed = false;
bool isDispensingCoffee = false;
int targetCoffeeAmount = 0;
int currentStateConfirmButton;
int lastStateConfirmButton = HIGH;

/*Set to your screen resolution and rotation*/
#define TFT_HOR_RES 170
#define TFT_VER_RES 320
#define TFT_ROTATION LV_DISP_ROTATION_270

/*LVGL draw into this buffer, 1/10 screen size usually works well. The size is in bytes*/
#define DRAW_BUF_SIZE (TFT_HOR_RES * TFT_VER_RES / 2 * (LV_COLOR_DEPTH / 8))
void *draw_buf;

void my_disp_flush(lv_display_t *disp, const lv_area_t *area, uint8_t *px_map) {
  /*Copy `px map` to the `area`*/

  /*For example ("my_..." functions needs to be implemented by you)
  uint32_t w = lv_area_get_width(area);
  uint32_t h = lv_area_get_height(area);

  my_set_window(area->x1, area->y1, w, h);
  my_draw_bitmaps(px_map, w * h);
   */

  /*Call it to tell LVGL you are ready*/
  lv_display_flush_ready(disp);
}

/*use Arduinos millis() as tick source*/
static uint32_t my_tick(void) {
  return millis();
}

void setup() {
  Serial.begin(115200);
  setupScale();
  createScaleTask();
  myServo.attach(3);
  myServo.write(0);
  pinMode(BTN_1, INPUT_PULLUP);
  pinMode(BTN_2, INPUT_PULLUP);
  pinMode(CONFIRM_BTN, INPUT_PULLUP);

  //LVGL Initialization
  lv_init();

  draw_buf = heap_caps_malloc(DRAW_BUF_SIZE, MALLOC_CAP_DMA | MALLOC_CAP_INTERNAL);
  /*Set a tick source so that LVGL will know how much time elapsed. */
  lv_tick_set_cb(my_tick);
  // lv_draw_buf_init(&disp_buf, buf_1, buf_2, TFT_HOR_RES*10);
  lv_display_t *disp = lv_tft_espi_create(TFT_HOR_RES, TFT_VER_RES, draw_buf, DRAW_BUF_SIZE);
  lv_display_set_rotation(disp, TFT_ROTATION);
  Serial.print("setup() running on core ");
  Serial.println(xPortGetCoreID());

  initializeUI();
}

void testServo() {
  myServo.write(0);
  delay(2000);
  myServo.write(60);
  delay(2000);
}

void loop() {
  testServo();

  // currentStateButton1 = digitalRead(BTN_1);
  // currentStateButton2 = digitalRead(BTN_2);
  // currentStateConfirmButton = digitalRead(CONFIRM_BTN);

  // if (currentStateButton1 == HIGH && lastStateButton1 == LOW) {
  //   Serial.println("- button pressed");
  //   if (currentScreenIndex == 0) {
  //     decreaseWeightValue();
  //   }

  //   if (currentScreenIndex == 1 || currentScreenIndex == 2 || currentScreenIndex == 3) {
  //     goToInputScreen();
  //     currentScreenIndex = 0;
  //     isDispensingCoffee = false;
  //   }
  // }

  // if (currentStateButton2 == HIGH && lastStateButton2 == LOW) {
  //   Serial.println("+ button pressed");
  //   if (currentScreenIndex == 0) {
  //     increaseWeightValue();
  //   }
  //   if (currentScreenIndex == 1 || currentScreenIndex == 2 || currentScreenIndex == 3) {
  //     goToInputScreen();
  //     currentScreenIndex = 0;
  //     isDispensingCoffee = false;
  //   }
  // }

  // if (currentStateConfirmButton == HIGH && lastStateConfirmButton == LOW) {
  //   Serial.println("Proceed button pressed");
  //   if (currentScreenIndex == 0) {
  //     proceedToConfirmScreen();
  //     currentScreenIndex = 1;
  //   } else if (currentScreenIndex == 1) {
  //     if (scaleZeroed == true) {
  //       procceedToProgressScreen();
  //       currentScreenIndex = 2;
  //       isDispensingCoffee = true;
  //       targetCoffeeAmount = getCoffeeAmountToDispense();
  //     } else {
  //       setupScale();
  //       scaleZeroed = true;
  //     }
  //   }
  // }


  // lastStateButton1 = currentStateButton1;
  // lastStateButton2 = currentStateButton2;
  // lastStateConfirmButton = currentStateConfirmButton;

  // if (isDispensingCoffee && currentScreenIndex == 2) {
  //   long reading = getScaleReading();
  //   if ( reading < targetCoffeeAmount) {
  //     Serial.println("Should dispense more coffee");
  //     updateProgress(reading);
  //     Serial.println(reading);
  //     myServo.write(0);
  //     delay(300);  // Wait 1 second
  //     myServo.write(180);
  //   } else if (reading > targetCoffeeAmount && currentScreenIndex == 2) {
  //     goToSuccessScreen();
  //     currentScreenIndex = 3;
  //   }
  // }

  //   // LVGL
  // unsigned int tickPeriod = millis() - lastTickMillis;
  // lv_tick_inc(tickPeriod);
  // lastTickMillis = millis();
  // lv_timer_handler(); /* let the GUI do its work */
}