#include "dashboard.h"
#include "io.h"
#include "box.h"
#include "time_func.h"
#include "sensor.h"
#include "atask.h"
#include "main.h"
#include "clock.h"
#include <Arduino.h>
#include <TFT_eSPI.h>

typedef struct
{
    dashboard_mode_et mode;
    bool show_sensor_value;
    bool update_now;
    bool force_show_big_time;
    bool fast_forward;
    //bool show_basic_rows;
    uint8_t sensor_indx;
    uint8_t menu_sensor_indx;
    uint8_t basic_row_indx;
    bool    basic_row_updated;
} dashboard_ctrl_st;

typedef struct
{
    //uint16_t    state;
    uint16_t    bl_pwm;
    uint32_t    timeout;
    uint16_t    light_state;
    uint16_t    ldr_value;
    uint8_t     pir_value;
} dashboard_backlight_st;

dashboard_ctrl_st dashboard_ctrl    = {DASHBOARD_TIME_TEMPERATURE, false, true, false, 1, 0, 0, false};
dashboard_backlight_st backlight = {0};

extern clock_st clock_mgr;   // from clock.cpp
//extern void tm_to_string(const struct tm *t, char *buff, size_t len);
extern box_group_st boxgr[];
extern sensor_data_point_st sensor_data_point[];
extern basic_time_st basic_time;

static uint8_t prev_minute = 99;
static uint32_t next_sensor_update = 0;

void dashboard_backlight_task(void);

//                      123456789012345   ival  next  state  prev  cntr flag  call backup
atask_st dbh      =   {"Dashboard SM   ", 1000,   0,     0,  255,    0,   1,  dashboard_update_task };
atask_st blh      =   {"Backlight task ", 1000,   0,     0,  255,    0,   1,  dashboard_backlight_task };

void dashboard_clear(void)
{
    uint8_t bindx = box_get_indx(BOX_GROUP_1, 0, 0);
    box_paint(bindx, BOX_SCHEME_UNDEF);
    box_show_one(bindx);
}

void dashboard_initialize(void)
{
    Serial.println("dashbord_initialize");
    atask_add_new(&dbh);
    atask_add_new(&blh);
    dashboard_clear();
    Serial.println(" . . .dashbord_initialize completed");
}

void dashboard_set_mode(dashboard_mode_et new_mode)
{
   dashboard_ctrl.mode = new_mode; 
   dbh.state = 0;
}
void dashboard_set_update_now(void)
{
    dashboard_ctrl.update_now = true;
}

static bool box_valid(uint8_t group, uint8_t bindx)
{
    if (group >= BOX_GROUP_NBR_OF) return false;
    if (bindx >= boxgr[group].nbr_r) return false;
    uint8_t idx = box_get_indx(group, bindx);
    if (idx >= BOX_MAX_NUMBER) return false;
    return true;
}

void dashboard_show_sensor_print(void){
    dashboard_set_mode(DASHBOARD_BASIC_ROWS);
}
void dashboard_show_time_sensor(void){
    dashboard_set_mode(DASHBOARD_TIME_TEMPERATURE);
}

static bool box_index_ok(uint8_t idx)
{
    return idx < BOX_MAX_NUMBER;
}

void dashboard_big_time(void)
{
    uint8_t idx_time_big  = box_get_indx(BOX_GROUP_4, 0, 0);
    // use safe clock, not DateTime/RTC
    const struct tm *t = &clock_mgr.my_time;

    uint8_t minute = t->tm_min;
    if (minute == prev_minute) return;
    prev_minute = minute;

    char buff[40];
    snprintf(buff, sizeof(buff), " %02d:%02d", basic_time.hour, basic_time.minute);
    box_paint(idx_time_big, BOX_SCHEME_TIME);
    box_print_text(idx_time_big, buff);

    uint8_t info_indx = box_get_indx(BOX_GROUP_TOP_INFO, 0, 0);
    snprintf(buff, sizeof(buff), " %04d-%02d-%02d", basic_time.year, basic_time.month, basic_time.day);
    box_paint(info_indx, BOX_SCHEME_INFO);
    box_print_text(info_indx, buff);

}

// void sensor_tft_clear_all(void);
// bool sensor_tft_add_one(char *sensp, char sensu);
// void sensor_tft_print_all(void);
// bool sensor_first_tft(void);
// bool sensor_next_tft(void);
// sens_tft_et sensor_get_tft_value(float *fval);
// value_type_et sensor_get_tft_value_type_indx(void);


void dashboard_show_sensor_value(value_type_et value_type)
{
    // TODO ignore value type
    char buff[40];
    char label[MAX_TOKEN_LEN];
    uint8_t row= 0;
    uint8_t col= 0;
    uint8_t indx = 0;
    uint8_t bindx;
    bool    do_continue = true;
    float   fval = 99.9;
    sens_tft_et sens_status;

    do_continue = sensor_first_tft();
    while((indx < 10) && do_continue)
    {
        sens_status = sensor_get_tft_value(&fval, label);
        switch(sens_status)
        {
            case SENS_TFT_INDX_ERR:
                // Serial.println("TFT sensor index error");
                break;
            case SENS_TFT_NOT_DEF:
                // Serial.println("TFT sensor not defined");
                break;
            case SENS_TFT_NO_SENSOR:
                // Serial.println("TFT sensor missing");
                break;
            case SENS_TFT_NO_VALUE:
                // Serial.println("TFT sensor value missing");
                break;
            case SENS_TFT_AVAIL:
                // Serial.println("TFT sensor is available");
                bindx = box_get_indx(BOX_GROUP_MID_5X2, row, col);
                // float val = sensor_get_value(i, value_type);
                snprintf(buff, sizeof(buff), "%s: %.1f", label, fval);
                //snprintf(buff, sizeof(buff), "i: %d, row: %d col: %d", i, row, col);
                box_paint(bindx, BOX_SCHEME_SENSOR);
                box_print_text(bindx, buff);
                if(col == 1){
                    col = 0; 
                    if(row < box_get_nbr_of_rows(BOX_GROUP_MID_5X2)) row++;
                }
                else col = 1;
                break;
            case SENS_TFT_UNDEF:
                // Serial.println("TFT sensor is undefined");
                break;
            default:
                Serial.println("TFT sensor is undefined");
                break;
             
        }
        indx++;
        do_continue = sensor_next_tft();
    }



    // for(uint8_t i = 1; i < SENSOR_NBR_OF; i++)
    // {
    //     if(sensor_get_updated(i)){
    //         uint8_t bindx = box_get_indx(BOX_GROUP_MID_5X2, row, col);
    //         float val = sensor_get_value(i, value_type);
    //         snprintf(buff, sizeof(buff), "%s: %.1f", sensor_get_label(i), val);
    //         //snprintf(buff, sizeof(buff), "i: %d, row: %d col: %d", i, row, col);
    //         box_paint(bindx, BOX_SCHEME_SENSOR);
    //         box_print_text(bindx, buff);
    //         if(col == 1){
    //             col = 0; 
    //             if(row < box_get_nbr_of_rows(BOX_GROUP_MID_5X2)) row++;
    //         }
    //         else col = 1;
    //     }
    // }

    // uint8_t info_indx = box_get_indx(BOX_GROUP_TOP_INFO, 1, 0);
    // box_paint(info_indx, BOX_SCHEME_INFO);
    // box_print_text(info_indx, sensor_get_value_label(value_type));

}
void dashboard_next_sensor(void)
{
    // dashboard_ctrl.menu_sensor_indx++;
    // if(dashboard_ctrl.menu_sensor_indx >= AIO_SUBS_NBR_OF) dashboard_ctrl.menu_sensor_indx = AIO_SUBS_FIRST;
    // subs_data[dashboard_ctrl.menu_sensor_indx].show_next_ms = 0              ;
    // dashboard_ctrl.sensor_indx = dashboard_ctrl.menu_sensor_indx;
    // Serial.printf("dashboard_ctrl.menu_sensor_indx=%d\n",dashboard_ctrl.menu_sensor_indx);
    // dashboard_ctrl.fast_forward = true;
}

void dashboard_previous_sensor(void)
{
    // if(dashboard_ctrl.menu_sensor_indx <= 1 ) dashboard_ctrl.menu_sensor_indx = AIO_SUBS_NBR_OF -1;
    // else dashboard_ctrl.menu_sensor_indx--;
    // subs_data[dashboard_ctrl.menu_sensor_indx].show_next_ms = 0;
    // dashboard_ctrl.sensor_indx = dashboard_ctrl.menu_sensor_indx;
    // Serial.printf("dashboard_ctrl.menu_sensor_indx=%d\n",dashboard_ctrl.menu_sensor_indx);
    // dashboard_ctrl.fast_forward = true;
}


void dashboard_update_task(void)
{
    static uint32_t next_step_ms = 0;

    switch (dbh.state)
    {
        case 0:
            box_clear_group(BOX_GROUP_1);
            dbh.state = 10;
            break;

        case 10:
            dashboard_big_time();
            dbh.state = 20;
            break;

        case 20:
            switch(dashboard_ctrl.mode)
            {
                case DASHBOARD_TIME_TEMPERATURE:
                    dashboard_big_time();
                    dashboard_show_sensor_value(VALUE_TEMPERATURE);
                    next_step_ms = millis() + 10000;
                    dbh.state = 30;
                    break;
                case DASHBOARD_TIME_HUMIDITY:
                    dashboard_big_time();
                    dashboard_show_sensor_value(VALUE_HUMIDITY);
                    next_step_ms = millis() + 10000;
                    dbh.state = 30;
                    break;
                case DASHBOARD_TIME_BATTERY:
                    dashboard_big_time();
                    dashboard_show_sensor_value(VALUE_BAT);
                    next_step_ms = millis() + 10000;
                    dbh.state = 30;
                    break;
                case DASHBOARD_BASIC_ROWS:
                    break;
            }
        case 30:
            if ((millis() > next_step_ms) || dashboard_ctrl.update_now) {
                dashboard_ctrl.update_now = false;
                dashboard_ctrl.mode = DASHBOARD_TIME_TEMPERATURE;
                dbh.state = 10;
            }
            break;
    }
}

void dashboard_backlight_task(void)
{
    backlight.ldr_value = analogRead(PIN_LDR_AN);
    backlight.pir_value = digitalRead(PIN_PIR);

    switch(blh.state)
    {
        case 0:
            blh.state = 10; //dark
            break;
        case 10:
            if(backlight.ldr_value > 700 ) backlight.bl_pwm = 20;
            else if(backlight.ldr_value > 500 ) backlight.bl_pwm = 50;
            else if(backlight.ldr_value > 200 ) backlight.bl_pwm = 100;
            else backlight.bl_pwm = 255;
            backlight.timeout = millis() + 1000; 
            analogWrite(PIN_TFT_LED, backlight.bl_pwm);
            blh.state = 20;
            break;
        case 20:
            if (millis() > backlight.timeout) blh.state = 10;
            break;
        case 100: 
            if (backlight.pir_value){
                backlight.bl_pwm = 50;
                backlight.timeout = millis() + 10000; 
                blh.state = 105;
            } 
            else {
                backlight.bl_pwm = 30;           
                blh.state = 10;
            }
            break;
        case 105:
            if (millis() > backlight.timeout) blh.state = 10;
            break;
        case 200: 
            if (backlight.pir_value){
                backlight.bl_pwm = 120;
                backlight.timeout = millis() + 10000; 
                blh.state = 205;
            } 
            else {
                backlight.bl_pwm = 80;           
                blh.state = 10;
            }
            break;
        case 205:
            if (millis() > backlight.timeout) blh.state = 10;
            break;
        case 300: 
            if (backlight.pir_value){
                backlight.bl_pwm = 1023;
                backlight.timeout = millis() + 10000; 
                blh.state = 305;
            } 
            else {
                backlight.bl_pwm = 200;           
                blh.state = 10;
            }
            break;
        case 305:
            if (millis() > backlight.timeout) blh.state = 10;
            break;
    }
    analogWrite(PIN_TFT_LED, backlight.bl_pwm);
    //analogWrite(PIN_TFT_LED, 200);
}

