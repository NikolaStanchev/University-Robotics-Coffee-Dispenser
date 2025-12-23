#include <TFT_eSPI.h>
#include <lvgl.h>
#include <string> 

extern int scaleMaxWeight;
extern int scaleIncrement;
lv_obj_t *tick_value_change_obj;
uint32_t active_theme_index = 0;

typedef struct _objects_t {
    lv_obj_t *main;
    lv_obj_t *zeroing_screen;
    lv_obj_t *input_screen;
    lv_obj_t *input_field;
    lv_obj_t *checkbox;
    lv_obj_t *spinner;
    lv_obj_t *success_screen;
    lv_obj_t *obj0;
    lv_obj_t *obj1;
    lv_obj_t *mainProgressLabel;
} objects_t;

objects_t objects;

void tick_screen_main() {
}

void tick_screen_zeroing_screen() {
}

void tick_screen_input_screen() {
}

void tick_screen_success_screen() {
}

void create_screen_main() {
    lv_obj_t *obj = lv_obj_create(0);
    objects.main = obj;
    lv_obj_set_pos(obj, 0, 0);
    lv_obj_set_size(obj, 320, 170);
    {
        lv_obj_t *parent_obj = obj;
        {
            lv_obj_t *obj = lv_obj_create(parent_obj);
            lv_obj_set_pos(obj, 0, 0);
            lv_obj_set_size(obj, 320, 170);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            {
                lv_obj_t *parent_obj = obj;
                {
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    lv_obj_set_pos(obj, 98, 0);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_label_set_text(obj, "Coffee Dispenser");
                }
            }
        }
        {
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.mainProgressLabel = obj;
            lv_obj_set_pos(obj, 127, 55);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_label_set_text(obj, "0 GRAMS");
        }
        {
            lv_obj_t *obj = lv_bar_create(parent_obj);
            lv_obj_set_pos(obj, 0, 121);
            lv_obj_set_size(obj, 320, 49);
            lv_bar_set_value(obj, 25, LV_ANIM_OFF);
            lv_obj_set_style_radius(obj, 10, LV_PART_INDICATOR | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 10, LV_PART_MAIN | LV_STATE_DEFAULT);
        }
    }
    
    tick_screen_main();
}

void create_screen_zeroing_screen() {
    lv_obj_t *obj = lv_obj_create(0);
    objects.zeroing_screen = obj;
    lv_obj_set_pos(obj, 0, 0);
    lv_obj_set_size(obj, 320, 170);
    {
        lv_obj_t *parent_obj = obj;
        {
            lv_obj_t *obj = lv_obj_create(parent_obj);
            lv_obj_set_pos(obj, 0, 0);
            lv_obj_set_size(obj, 320, 170);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            {
                lv_obj_t *parent_obj = obj;
                {
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    lv_obj_set_pos(obj, 43, 10);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_style_text_align(obj, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text(obj, "Before starting, please press the\nbutton to zero the scale");
                }
                {
                    lv_obj_t *obj = lv_checkbox_create(parent_obj);
                    objects.checkbox = obj;
                    lv_obj_set_pos(obj, 91, 133);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_checkbox_set_text(obj, "SCALE ZEROED");
                    lv_obj_set_style_radius(obj, 25, LV_PART_INDICATOR | LV_STATE_DEFAULT);
                    lv_obj_set_style_anim_time(obj, 2, LV_PART_INDICATOR | LV_STATE_DEFAULT);
                }
            }
        }
        {
            lv_obj_t *obj = lv_spinner_create(parent_obj);
            objects.spinner = obj;
            lv_obj_set_pos(obj, 120, 45);
            lv_obj_set_size(obj, 80, 80);
        }
    }
    
    tick_screen_zeroing_screen();
}

void create_screen_input_screen() {
    lv_obj_t *obj = lv_obj_create(0);
    objects.input_screen = obj;
    lv_obj_set_pos(obj, 0, 0);
    lv_obj_set_size(obj, 320, 170);
    {
        lv_obj_t *parent_obj = obj;
        {
            lv_obj_t *obj = lv_textarea_create(parent_obj);
            objects.input_field = obj;
            lv_obj_set_pos(obj, 85, 50);
            lv_obj_set_size(obj, 150, 70);
            lv_textarea_set_max_length(obj, 128);
            lv_textarea_set_text(obj, "100");
            lv_textarea_set_one_line(obj, true);
            lv_textarea_set_password_mode(obj, false);
            lv_obj_set_style_text_align(obj, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
        }
        {
            lv_obj_t *obj = lv_btn_create(parent_obj);
            lv_obj_set_pos(obj, 246, 50);
            lv_obj_set_size(obj, 60, 35);
            {
                lv_obj_t *parent_obj = obj;
                {
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    lv_obj_set_pos(obj, 0, 0);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text(obj, "+");
                }
            }
        }
        {
            lv_obj_t *obj = lv_btn_create(parent_obj);
            lv_obj_set_pos(obj, 16, 51);
            lv_obj_set_size(obj, 60, 35);
            {
                lv_obj_t *parent_obj = obj;
                {
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    lv_obj_set_pos(obj, 0, 0);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text(obj, "-");
                }
            }
        }
        {
            lv_obj_t *obj = lv_label_create(parent_obj);
            lv_obj_set_pos(obj, 76, 12);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_label_set_text(obj, "Enter amount of coffee");
        }
        {
            lv_obj_t *obj = lv_label_create(parent_obj);
            lv_obj_set_pos(obj, 134, 96);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_label_set_text(obj, "GRAMS");
        }
    }
    
    tick_screen_input_screen();
}

void create_screen_success_screen() {
    lv_obj_t *obj = lv_obj_create(0);
    objects.success_screen = obj;
    lv_obj_set_pos(obj, 0, 0);
    lv_obj_set_size(obj, 320, 170);
    {
        lv_obj_t *parent_obj = obj;
        {
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.obj1 = obj;
            lv_obj_set_pos(obj, 0, 0);
            lv_obj_set_size(obj, 320, 170);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xff25d50d), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
        }
        {
            lv_obj_t *obj = lv_label_create(parent_obj);
            lv_obj_set_pos(obj, 136, 41);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_label_set_text(obj, "DONE!");
        }
        {
            lv_obj_t *obj = lv_label_create(parent_obj);
            lv_obj_set_pos(obj, 85, 69);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_label_set_text(obj, "DISPENSED COFFEE:");
        }
        {
            lv_obj_t *obj = lv_label_create(parent_obj);
            lv_obj_set_pos(obj, 147, 103);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_label_set_text(obj, "200");
        }
    }
    
    tick_screen_success_screen();
}


typedef void (*tick_screen_func_t)();
tick_screen_func_t tick_screen_funcs[] = {
    tick_screen_main,
    tick_screen_zeroing_screen,
    tick_screen_input_screen,
    tick_screen_success_screen
};
void tick_screen(int screen_index) {
    tick_screen_funcs[screen_index]();
}

void initializeUI() {
  create_screen_main();
  create_screen_input_screen();
  create_screen_zeroing_screen();
  create_screen_success_screen();
  // Load the main screen on the display
  lv_screen_load(objects.input_screen);
}

void increaseWeightValue() {
  const char* currentStringValue;
  // const char* newStringValue;

  currentStringValue = lv_textarea_get_text(objects.input_field);
  int currentIntValue = atoi(currentStringValue);
  if (currentIntValue < scaleMaxWeight) {
    int newIntValue = currentIntValue + scaleIncrement;
    std::string newStringValue = std::to_string(newIntValue);
    lv_textarea_set_text(objects.input_field, newStringValue.c_str());
  }

}

void decreaseWeightValue() {
    const char* currentStringValue;
  currentStringValue = lv_textarea_get_text(objects.input_field);
  int currentIntValue = atoi(currentStringValue);

  if (currentIntValue > scaleIncrement) {
    int newIntValue = currentIntValue - scaleIncrement;
    std::string newStringValue = std::to_string(newIntValue);
    lv_textarea_set_text(objects.input_field, newStringValue.c_str());
  }
}

void proceedToConfirmScreen() {
  lv_screen_load(objects.zeroing_screen);
}

void procceedToProgressScreen() {
  lv_screen_load(objects.main);
}

void goToInputScreen() {
  lv_screen_load(objects.input_screen);
}

void goToSuccessScreen() {
    lv_screen_load(objects.success_screen);
}

void setZeroingDone() {
  lv_obj_add_state(objects.checkbox, LV_STATE_CHECKED);   /*Make the chekbox checked*/
}

int getCoffeeAmountToDispense() {
  const char* currentStringValue;
  currentStringValue = lv_textarea_get_text(objects.input_field);
  int currentIntValue = atoi(currentStringValue);
  return currentIntValue;
}

void updateProgress(int grams) {
    std::string newStringValue = std::to_string(grams);
    lv_label_set_text(objects.mainProgressLabel, newStringValue.c_str());
}