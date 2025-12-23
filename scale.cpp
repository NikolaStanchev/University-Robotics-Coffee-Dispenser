#include "HX711.h"
#include <Arduino.h>

// #include <stdio.h>
// #include <string.h>
// #include <sys/unistd.h>
// #include <sys/stat.h>
// #include "esp_err.h"
// #include "esp_log.h"
// #include "esp_vfs_fat.h"

const int LOADCELL_DOUT_PIN = 16;
const int LOADCELL_SCK_PIN = 4;
HX711 scale;
TaskHandle_t ScaleTask;

void setupScale() {
  Serial.begin(115200);
  scale.begin(LOADCELL_DOUT_PIN, LOADCELL_SCK_PIN);
  scale.set_scale(703.5828);
  scale.tare();
}

void Task1Code( void * parameter) {

  for(;;) {
    long reading = scale.get_units(10);
    // Serial.println("Current scale reading:");
    // Serial.println(reading);
  }

}

void createScaleTask() {
  xTaskCreatePinnedToCore(
    Task1Code,
    "ScaleTask",
    10000,
    NULL,
    0,
    &ScaleTask,
    0
  );
}

long getScaleReading() {
  long reading = scale.get_units(10);
  return reading;
}