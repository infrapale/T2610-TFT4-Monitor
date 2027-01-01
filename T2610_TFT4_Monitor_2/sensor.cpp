/*******************************************************************************
  sensor.cpp
********************************************************************************
    Sensors:  
      T Temperature   fp max 2 decimals
      H Humidity      integer 0..100
      L Lux           16 bit integer 
      l LDR           16 bit integer 
      C CO2           16 bit integer 
      ! Remark        max 16 char 
      P PIR           1/0
      N Counter       (16 bit)
      B Battery       fp 2 decimals

<S;#;RANTA;T1;24.1>
<S;#;RANTA;T1;24.1;W1;12.8>
<S;#;PIHA;T1;22.1;L1;2009.1>

<S;PIHA1;T;25.0;H;45;L;7>
<T;#;PING;2026;07;10;05;55>

********************************************************************************

*******************************************************************************/

#include <Arduino.h>
#include <stdio.h>
#include <string.h>

#include "main.h"
#include "sensor.h"
#include "msg.h"
#include "rfm.h"
#include "time_func.h"
#include "app.h"

#include "atask.h"


extern rfm_st rfm;

sensor_value_st value_array[MATRIX_WIDTH] = {0};

sens_ctrl_st sens_ctrl = {0};

sensor_data_point_st sensor_data_point[DATA_POINT_NBR_OF] ={0};


// xxsensor_st xxsensor[SENSOR_NBR_OF] =
// {   //                      L       label          undef,   temp    hum     pres    lux     pir     bat     val1    val2§§  updated
//     [SENSOR_UNDEFINED]          = {"Undef",     {   0,      0,      0,      0,      0,      0,      0,      0,      0}, false}, 
//     #if defined(SENSOR_VILLA_ASTRID)
//     [SENSOR_PIHA1]              = {"PIHA1",     {   0,      1,      2,      0,      3,      0,      0,      0,      0}, false}, 
//     [SENSOR_RANTA]              = {"RANTA",     {   0,      6,      7,      0,      0,      0,      0,      0,      0}, false}, 
//     [SENSOR_KHH]                = {"KHH",       {   0,     10,     11,      0,      0,      0,      0,      0,      0}, false}, 
//     [SENSOR_PARVEKE]            = {"Parveke",   {   0,     12,     13,      0,      0,      0,     14,      0,      0}, false}, 
//     [SENSOR_RUUVI_MH1]          = {"MH1-r",     {   0,     15,     16,      0,      0,      0,     17,      0,      0}, false}, 
//     [SENSOR_RUUVI_KHH]          = {"KHH-r",     {   0,     18,     19,      0,      0,      0,     20,      0,      0}, false}, 
//     [SENSOR_RUUVI_ULKO]         = {"Ulko-r",    {   0,     21,     22,      0,      0,      0,     23,      0,      0}, false}, 
//     [SENSOR_RUUVI_JAAKAAPPI]    = {"Jaakaappi", {   0,     24,     25,      0,      0,      0,     26,      0,      0}, false}, 
//     [SENSOR_RUUVI_PAKASTIN]     = {"Pakastin",  {   0,     27,     28,      0,      0,      0,     29,      0,      0}, false}, 
//     [SENSOR_RUUVI_TUPA]         = {"Tupa-r",    {   0,     30,     31,      0,      0,      0,     32,      0,      0}, false}, 
//     [SENSOR_RUUVI_PARVEKE]      = {"Parveke-r", {   0,     33,     34,      0,      0,      0,     35,      0,      0}, false}, 
//     [SENSOR_SCD30]              = {"SCD30",     {   0,     36,     37,      0,      0,      0,      0,     38,      0}, false}, 
//     [SENSOR_PING]               = {"Ping",      {   0,     39,     40,      0,      0,      0,      0,      0,      0}, false}, 
//     #elif defined(SENSOR_PORTIMO_POLKU)
//     [SENSOR_RUUVI_PORTIMO_1]    = {"Olohuone",  {   0,      1,      2,      0,      0,      0,      3,      0,      0}, false}, 
//     [SENSOR_RUUVI_PORTIMO_2]    = {"Keittio",   {   0,      4,      5,      0,      0,      0,      6,      0,      0}, false}, 
//     #endif
// };

sensor_unit_st tft_sens[SENSOR_TFT_FIELDS] = {0};

sensor_rep_st rep_sens[SENS_NBR_REP] = {0};

my_sensor_st xxmy_sensor[SENSOR_NBR_OF] =
{   //                      L       label          undef,   temp    hum     pres    lux     pir     bat     val1    val2§§  updated
    [SENSOR_UNDEFINED]          = {"Undef"}, 
    #if defined(SENSOR_VILLA_ASTRID)
    [SENSOR_PIHA1]              = {"PIHA1"}, 
    [SENSOR_RANTA]              = {"RANTA"}, 
    [SENSOR_KHH]                = {"KHH"}, 
    [SENSOR_PARVEKE]            = {"Parveke"}, 
    [SENSOR_RUUVI_MH1]          = {"MH1-r"}, 
    [SENSOR_RUUVI_KHH]          = {"KHH-r"}, 
    [SENSOR_RUUVI_ULKO]         = {"Ulko-r"}, 
    [SENSOR_RUUVI_JAAKAAPPI]    = {"Jaakaappi"}, 
    [SENSOR_RUUVI_PAKASTIN]     = {"Pakastin"}, 
    [SENSOR_RUUVI_TUPA]         = {"Tupa-r"}, 
    [SENSOR_RUUVI_PARVEKE]      = {"Parveke-r"}, 
    [SENSOR_SCD30]              = {"SCD30"}, 
    [SENSOR_PING]               = {"Ping"}, 
    #elif defined(SENSOR_PORTIMO_POLKU)
    [SENSOR_RUUVI_PORTIMO_1]    = {"Olohuone"}, 
    [SENSOR_RUUVI_PORTIMO_2]    = {"Keittio"}, 
    #endif
};


geber_st geber[SENSOR_MAX_NBR] = {0};

    
char value_label[VALUE_NBR_OF][10] =
{   //                     123456789
    [VALUE_UNDEFINED]   = "Undef    ",
    [VALUE_TEMPERATURE] = "Temp     ",
    [VALUE_HUMIDITY]    = "Hum      ",
    [VALUE_PRESS]       = "Press    ",
    [VALUE_LUX]         = "LUX      ",
    [VALUE_PIR]         = "PIR      ",
    [VALUE_BAT]         = "Bat      ",
    [VALUE_CO2]         = "CO2      ",
    [VALUE_2]           = "Value 2  ",

};



value_tags_st value_tags[VALUE_NBR_OF] =
{   //                     Tag  Label           Value    epoc
    [VALUE_UNDEFINED]   = {'#', "Undef    "},
    [VALUE_TEMPERATURE] = {'T', "Temp     "},
    [VALUE_HUMIDITY]    = {'H', "Hum      "},
    [VALUE_PRESS]       = {'P', "Press    "},
    [VALUE_LUX]         = {'L', "LUX      "},
    [VALUE_PIR]         = {'N', "PIR      "},
    [VALUE_BAT]         = {'B', "Bat      "},
    [VALUE_CO2]         = {'C', "CO2      "},
    [VALUE_2]           = {'2', "Value 2  "},

};


void sensor_task(void);
//                                  123456789012345   ival  next  state  prev  cntr flag  call backup
atask_st sensor_th           =    {"Sensor Task    ", 100,     0,     0,  255,    0,  1,  sensor_task };



void sensor_initialize(void)
{
    atask_add_new(&sensor_th);
}

value_type_et sensor_get_value_type_indx(char c)
{
    uint8_t type_indx = VALUE_UNDEFINED;
    value_type_et res_indx = VALUE_UNDEFINED;
    while(type_indx < VALUE_NBR_OF)
    {
        if( value_tags[type_indx].tag == c) {
            res_indx = (value_type_et)type_indx;
            type_indx = VALUE_NBR_OF;
        }
        else type_indx++;
    }
    return res_indx;
}


char *sensor_get_value_label(value_type_et value_type)
{
    return value_label[value_type];
}

void sensor_clear(uint8_t sindx)
{
    Serial.printf("Sensor Clear: %s\n", geber[sindx].label);
    //sensor_print(sindx);

    for(uint8_t val_indx = VALUE_TEMPERATURE; val_indx < VALUE_NBR_OF; val_indx++ )
    {
        uint8_t arr_indx = geber[sindx].data[val_indx].value = 0.0;
    }
}
//-----------------------------------------------------------------------

void sensor_tft_clear_all(void)
{
    for (uint8_t i = 0; i < SENSOR_TFT_FIELDS; i++)
    {
        tft_sens[i].label[0] = 0x00;
        tft_sens[i].unit = '#';
    }
}

bool sensor_tft_add_one(char *sensp, char sensu)
{
    uint8_t i = 0;
    bool    added = false;

    while((i < SENSOR_TFT_FIELDS) && !added)
    {
        if(tft_sens[i].label[0] == 0x00){
            strncpy(tft_sens[i].label, sensp, MAX_TOKEN_LEN);
            tft_sens[i].unit = sensu;
            added = true;
        }
        i++;
    }
    return added;
}

value_type_et sensor_get_tft_value_type_indx(void)
{
    return sensor_get_value_type_indx(tft_sens[sens_ctrl.tft_indx].unit);
}

void sensor_tft_print_all(void)
{
    uint8_t i = 0;
    while ((i < SENSOR_TFT_FIELDS ) && (tft_sens[i].label[0] != 0x00))
    {
        Serial.printf("%.20s %c\n", tft_sens[i].label, tft_sens[i].unit);
        i++;
    }
}


bool sensor_first_tft(void)
{
    sens_ctrl.tft_indx = 0;
    return true;
}

bool sensor_next_tft(void)
{
    bool is_ok = false;

    if(sens_ctrl.tft_indx < SENSOR_TFT_FIELDS - 1)
    {
        if(tft_sens[sens_ctrl.tft_indx+1].label[0] != 0x00)
        {
            sens_ctrl.tft_indx++;
            is_ok = true;
        }
    }
    return is_ok;
}

sens_tft_et sensor_get_tft_value(float *fval, char *label)
{
    int16_t sens_indx = 0;
    value_type_et value_indx;

    sens_tft_et sens_status = SENS_TFT_UNDEF;
    if(sens_ctrl.tft_indx >= SENSOR_TFT_FIELDS) sens_status = SENS_TFT_INDX_ERR;
    else if(tft_sens[sens_ctrl.tft_indx].label[0] == 0x00) sens_status = SENS_TFT_NO_SENSOR;

    if(sens_status == SENS_TFT_UNDEF)
    {
        sens_indx = sensor_find_label(tft_sens[sens_ctrl.tft_indx].label);
        value_indx =  sensor_get_value_type_indx(tft_sens[sens_ctrl.tft_indx].unit);
        // Serial.printf("ctrl tft_indx %d  sens = %d value = %d\n", sens_ctrl.tft_indx, sens_indx, value_indx);
        if(sens_indx >= 0){
            if(geber[sens_indx].data[value_indx].epoc > 0) {
                sens_status = SENS_TFT_AVAIL;
                *fval = geber[sens_indx].data[value_indx].value;
                strncpy(label, geber[sens_indx].label, MAX_TOKEN_LEN);
            }

        } else {
            sens_status = SENS_TFT_NO_SENSOR;
        }           
    }
    return sens_status;
}



// char sensor_get_tft_unit(void);
 


//-----------------------------------------------------------------------

void sensor_clear_all_rep(void)
{
    for(uint8_t rindx = 0; rindx < SENS_NBR_REP; rindx++)
    {
        memset(rep_sens[rindx].name, 0x00, SENS_REP_NAME_LEN);
        rep_sens[rindx].interval_min = 0;
        for(uint8_t sindx = 0; sindx < SENS_NBR_PER_REP; sindx++)
        {
            memset(rep_sens[rindx].sens[sindx].label, 0x00,MAX_TOKEN_LEN); 
        }
    }
}

int16_t sensor_add_new_rep(char *name, uint32_t ival_min)
{
    uint8_t i = 0;
    int16_t free = -1;

    while((i < SENS_NBR_REP) && (free == -1))
    {
        if (rep_sens[i].name[0] == 0x00){
            free = i;
            strncpy(rep_sens[i].name, name, SENS_REP_NAME_LEN);
            rep_sens[i].interval_min = ival_min;
        } 
    }
    return free;
}

void sensor_add_rep_param(uint8_t rep_indx, char *sensp, char sensu)
{
    for(uint8_t sindx = 0; sindx < SENS_NBR_PER_REP; sindx++)
    {
        if(rep_sens[rep_indx].sens[sindx].label[0] == 0x00)
        {
            strncpy(rep_sens[rep_indx].sens[sindx].label, sensp, MAX_TOKEN_LEN);
            rep_sens[rep_indx].sens[sindx].unit = sensu;
            sindx = SENS_NBR_PER_REP;
        } 
    }
}

void sensor_print_all_rep(void)
{
    for(uint8_t rindx = 0; rindx < SENS_NBR_REP; rindx++)
    {
        if(rep_sens[rindx].sens[0].label[0] != 0x00)
        {
            Serial.printf("%s  Interval %d\n",rep_sens[rindx].name, rep_sens[rindx].interval_min);
            for(uint8_t sindx = 0; sindx < SENS_NBR_PER_REP; sindx++)
            {
                if(rep_sens[rindx].sens[sindx].label[0] != 0x00) {
                    Serial.printf("    [%d]-%s %c\n", sindx, rep_sens[rindx].sens[sindx].label, rep_sens[rindx].sens[sindx].unit ); 
                } 
                else sindx = SENS_NBR_PER_REP;
            }
        }
    }
}

//-----------------------------------------------------------------------



void sensor_clear_all(void)
{
    for (uint8_t sindx = 0; sindx < SENSOR_NBR_OF; sindx++)
    {
        sensor_clear(sindx);
    }
}

void sensor_print(uint8_t sindx)
{
    Serial.printf("Sensor: %s\n", geber[sindx].label);
    for(uint8_t val_indx = VALUE_TEMPERATURE; val_indx < VALUE_NBR_OF; val_indx++ )
    {
        Serial.printf("%s  %0.2f: ",value_tags[val_indx].label, geber[sindx].data[val_indx].value);
    }
    Serial.println();
}

void sensor_value_print(uint8_t sindx, uint8_t vindx)
{
    char buff[80] = {0};

    {
        sprintf(buff,"<%s;%s;%0.2f>",
            geber[sindx].label,
            value_tags[vindx].label,
            geber[sindx].data[vindx].value
        );
        // Serial.println(buff);
    }
}

void sensor_send(uint8_t sindx)
{
    Serial.printf("Sending: %s\n", geber[sindx].label);
    for(uint8_t vindx = VALUE_TEMPERATURE; vindx < VALUE_NBR_OF; vindx++ )
    {
        sensor_value_print(sindx, vindx);
    }
}



int16_t sensor_find_label(char *label)
{
    int16_t pos = -1; 
    for (uint8_t i = 0; i < sens_ctrl.next_free; i++)
    {
        if (strncmp(label, geber[i].label, MAX_TOKEN_LEN) == 0) {
            pos = i;
        }
    }
    return pos;  
}


int16_t xxsensor_find_my_sensor(uint8_t sindx)
{
    if (sindx < SENSOR_NBR_OF)
        return 0;// sensor_find_label(my_sensor[sindx].label);
    else 
        return -1;
}



int16_t sensor_find_add_label(char *label)
{
    int16_t pos = -1; 
    for (uint8_t i = 0; i < sens_ctrl.next_free; i++)
    {
        if (strncmp(label, geber[i].label, MAX_TOKEN_LEN) == 0)
        {
            pos = i;
        }
    }
    if (pos == -1)
    {
        if  (sens_ctrl.next_free < SENSOR_MAX_NBR -1)
        {
            pos = sens_ctrl.next_free;
            sens_ctrl.next_free++;
            strncpy(geber[pos].label, label,MAX_TOKEN_LEN);
        }
    }
    return pos;  
}

void sensor_store_value(uint8_t sindx, uint8_t vindx, float fval)
{

    geber[sindx].data[vindx].value = fval;
    geber[sindx].data[vindx].epoc = millis();

    // uint8_t arr_indx = sensor[sindx].value_indx[vindx];
    // // Serial.printf("sindx: %d vindx: %d arr_indx: %d fval: %f\n", sindx, vindx, arr_indx, fval);
    // if((vindx > VALUE_UNDEFINED) && (vindx < VALUE_NBR_OF))
    // {
    //     value_array[arr_indx].last = fval;
    //     if(value_array[arr_indx].daily_cntr == 0) 
    //         value_array[arr_indx].min = fval;
    //     else
    //         if(fval < value_array[arr_indx].min) value_array[arr_indx].min = fval;
    //     if(fval > value_array[arr_indx].max) value_array[arr_indx].max = fval;
    //     value_array[arr_indx].daily_sum += fval;
    //     value_array[arr_indx].daily_cntr++;
    //     value_array[arr_indx].updated = true;
    //     value_array[arr_indx].average = value_array[arr_indx].daily_sum / value_array[arr_indx].daily_cntr;

    //     sensor_data_point[sens_ctrl.cursor].sensor_indx = sindx;
    //     sensor_data_point[sens_ctrl.cursor].unit_indx = vindx;
    //     sensor_data_point[sens_ctrl.cursor].epoch = sens_ctrl.cursor;
    //     sensor_data_point[sens_ctrl.cursor].value = fval;
    //     if(sens_ctrl.cursor < DATA_POINT_NBR_OF -1) sens_ctrl.cursor++;
    //     else sens_ctrl.cursor = 0;


    // }
    // //sensor_print(sindx);
}

float sensor_get_value(uint8_t sindx, uint8_t vindx)
{
    float fl = 0.0;
    if(sindx < sens_ctrl.next_free){
        fl = geber[sindx].data[vindx].value;
    }
    return fl;
}

char *sensor_get_label(uint8_t sindx)
{
    return geber[sindx].label;
}

bool sensor_get_updated(uint8_t sindx)
{
    return geber[sindx].updated;
}


uint8_t sensor_save_values(uint8_t sindx)
{
    uint8_t findx = 2;
    bool    do_continue = true;
    uint8_t saved_values = 0;

    while ((findx < rfm.rx.field_count-1) && do_continue)
    {
        char *end;
        float fval = strtof(rfm.rx.field[findx+1], &end);
        if ((end == rfm.rx.field[findx+1]) || (*end != '\0'))
        {
            do_continue = false;
        }
        else
        {
            switch(rfm.rx.field[findx][0])
            {
                case VALUE_TAG_TEMP:
                    sensor_store_value(sindx, VALUE_TEMPERATURE, fval);
                    break;
                case VALUE_TAG_HUM:
                    sensor_store_value(sindx, VALUE_HUMIDITY, fval);
                    break;
                case VALUE_TAG_PRESS:
                    sensor_store_value(sindx, VALUE_PRESS, fval);
                    break;
                case VALUE_TAG_LUX:
                    sensor_store_value(sindx, VALUE_LUX, fval);
                    break;
                case VALUE_TAG_PIR:
                    sensor_store_value(sindx, VALUE_PIR, fval);
                    break;
                case VALUE_TAG_BAT:
                    sensor_store_value(sindx, VALUE_BAT, fval);
                    break;
                case VALUE_TAG_CO2:
                    sensor_store_value(sindx, VALUE_CO2, fval);
                    break;
                case VALUE_TAG_2:
                    sensor_store_value(sindx, VALUE_2, fval);
                    break;
            }
        }
        findx += 2;
    }
    //sensor_print(sindx);
    geber[sindx].updated = true;
    return saved_values;

} 

void sensor_process_msg(uint8_t  nbr_fields)
{
    uint8_t sindx = SENSOR_UNDEFINED;

    // Serial.printf("Split nbr %d\n",nbr_fields);
    // msg_sub_print(&rfm.rx);

    switch(rfm.rx.field[0][0])
    {
        case 'S':
            sindx = sensor_find_add_label(rfm.rx.field[1]);
            if (sindx >= 0) {
                sensor_save_values(sindx);
            } else {
                Serial.println("Max Nbr of Sensors Error");
            }
            break;
        case 'T':
            time_set_comm_date_time(&rfm.rx);
            break;
        case 'C':
            app_process_conf_msg(&rfm.rx);
            break;
         
    }
    

}


void sensor_task(void)
{
    static uint32_t next_send;
    static uint8_t sensor_indx;
    static uint8_t value_indx;
    // Serial.printf("sensor_task: state: %d sensor: %d value: %d\n", sensor_th.state, sensor_indx, value_indx);
    switch(sensor_th.state)
    {
        case 0:
            sensor_th.state = 10;
            sensor_indx = SENSOR_UNDEFINED;
            value_indx = VALUE_TEMPERATURE;
            break;
        case 10:
            sensor_indx++;
            if (sensor_indx >= SENSOR_NBR_OF){
                sensor_indx = 1;   /// HESSU
                value_indx = VALUE_TEMPERATURE;
            } 
            sensor_th.state = 15;
            break;
        case 15:
            if (geber[sensor_indx].updated) sensor_th.state = 30;
            else sensor_th.state = 10;
            break;
        case 20:
            sensor_th.state = 10;
            break;
        case 30:
            sensor_value_print(sensor_indx, value_indx);
            {
                next_send = millis() + 60000;
                sensor_th.state = 40;
            }            
            break;
        case 40:
            if(millis() > next_send) sensor_th.state = 50;
            break;
        case 50:
            value_indx++;
            if(value_indx >= VALUE_NBR_OF) 
            {
                value_indx = VALUE_TEMPERATURE;
                sensor_th.state = 10;
            }    
            else {
                sensor_th.state = 15;
            }
            break;
        case 100:
            sensor_th.state = 10;
            break;
    }
}

// <S;PIHA1;T;25.3;H;43;L;9>
// Split nbr 8
// Message fields; 8
// [0] = S
// [1] = PIHA1
// [2] = T
// [3] = 25.3
// [4] = H
// [5] = 43
// [6] = L
// [7] = 9





