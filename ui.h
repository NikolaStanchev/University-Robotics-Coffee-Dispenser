#ifndef _COFFEE_DISPENSER
#define  _COFFEE_DISPENSER
#include <lvgl.h>
#include <TFT_eSPI.h>

typedef struct _objects_t {
    lv_obj_t *main;
    lv_obj_t *zeroing_screen;
    lv_obj_t *input_screen;
    lv_obj_t *input_field;
    lv_obj_t *success_screen;
    lv_obj_t *obj0;
    lv_obj_t *obj1;
    lv_obj_t *mainProgressLabel;
} objects_t;

extern objects_t objects;

void create_screen_main();
void tick_screen_main();
void initializeUI();
void increaseWeightValue();
void decreaseWeightValue();
void proceedToConfirmScreen();
void procceedToProgressScreen();
void goToInputScreen();
void setZeroingDone();
int getCoffeeAmountToDispense();
void goToSuccessScreen();
void updateProgress(int);
#endif