#ifndef __SENSOR_H__
#define __SENSOR_H__

#define MAX_TOKENS      16
#define MAX_TOKEN_LEN   16

#define  MATRIX_WIDTH   40
#define  MATRIX_DEPTH   200
#define  SENSOR_MAX_NBR         32
#define  MY_SENSOR_MAX_NBR      32
#define  DATA_POINT_NBR_OF       1000
#define  SENSOR_TFT_FIELDS       10
#define  SENS_NBR_PER_REP       10
#define  SENS_NBR_REP           8
#define  SENS_REP_NAME_LEN      16

typedef enum
{
    VALUE_TAG_UNDEF  = '#',
    VALUE_TAG_TEMP   = 'T',
    VALUE_TAG_HUM    = 'H',    
    VALUE_TAG_PRESS  = 'P',
    VALUE_TAG_LUX    = 'L',
    VALUE_TAG_PIR    = 'N',   
    VALUE_TAG_BAT    = 'B',   
    VALUE_TAG_CO2    = 'C',   
    VALUE_TAG_2      = '2',  
    VALUE_TAG_NBR_OF 
} sensor_value_et;  

typedef enum
{
    VALUE_UNDEFINED = 0,
    VALUE_TEMPERATURE,
    VALUE_HUMIDITY,
    VALUE_PRESS,
    VALUE_LUX,
    VALUE_PIR,
    VALUE_BAT,
    VALUE_CO2,
    VALUE_2,
    VALUE_NBR_OF
}  value_type_et;


typedef enum
{
    SENS_TFT_UNDEF  = 0,
    SENS_TFT_INDX_ERR,
    SENS_TFT_NOT_DEF,
    SENS_TFT_NO_SENSOR,
    SENS_TFT_NO_VALUE,
    SENS_TFT_AVAIL,
    SENS_TFT_NBR_OF
} sens_tft_et;


// typedef enum
// {
//     UNIT_TYPE_TEMPERATURE = 0,
//     UNIT_TYPE_HUMIDITY,
//     UNIT_TYPE_PRESSURE,
//     UNIT_TYPE_LUX,
//     UNIT_TYPE_PIR,
//     UNIT_TYPE_FLOAT1,
//     UNIT_TYPE_FLOAT2,
//     UNIT_TYPE_NBR_OF,
// } sensor_unit_type_et;


typedef enum
{
    SENSOR_UNDEFINED = 0,
    #if defined(SENSOR_VILLA_ASTRID)
    SENSOR_PIHA1,
    SENSOR_RANTA,
    SENSOR_KHH,
    SENSOR_PARVEKE,
    SENSOR_RUUVI_MH1,
    SENSOR_RUUVI_KHH,
    SENSOR_RUUVI_ULKO,
    SENSOR_RUUVI_JAAKAAPPI,
    SENSOR_RUUVI_PAKASTIN,
    SENSOR_RUUVI_TUPA,
    SENSOR_RUUVI_PARVEKE,
    SENSOR_SCD30,
    SENSOR_PING,
    #elif defined(SENSOR_PORTIMO_POLKU)
    SENSOR_RUUVI_PORTIMO_1,
    SENSOR_RUUVI_PORTIMO_2,
    #endif
    SENSOR_NBR_OF,
} sensor_et;

typedef struct
{
    char tag;
    char label[MAX_TOKEN_LEN];
} value_tags_st;

typedef struct
{
    float value;
    uint32_t epoc;
} datei_st;



typedef struct
{
    char            label[MAX_TOKEN_LEN];
    datei_st        data[ VALUE_NBR_OF];
    uint8_t         xxvalue_indx[VALUE_NBR_OF];
    bool            updated;
    uint32_t        last_epoc;
} geber_st;

typedef struct
{
    float last;
    float min;
    float max;
    float average;
    float daily_sum;
    uint16_t    daily_cntr;
    bool        updated;

} sensor_value_st;

typedef struct
{
    uint16_t next_free;
    uint16_t cursor;
    uint8_t  tft_indx;
} sens_ctrl_st;

typedef struct
{
    uint32_t    epoch;
    uint8_t     sensor_indx;
    uint8_t     unit_indx;
    float       value;
} sensor_data_point_st;



typedef struct
{
    char            label[MAX_TOKEN_LEN];
} my_sensor_st;

typedef struct 
{
    char            label[MAX_TOKEN_LEN];
    char            unit;
} sensor_unit_st;

typedef struct
{
    char            name[SENS_REP_NAME_LEN];
    uint32_t        interval_min;
    sensor_unit_st  sens[SENS_NBR_PER_REP];
} sensor_rep_st;

typedef struct
{
    char        label[MAX_TOKEN_LEN];
    float       temperature;
    float       humidity;
    float       lux;
    float       pir;
    float       value1;
    float       value2;
    bool        updated;
} xxsensor_st;

// typedef struct
// {
//     char        label[MAX_TOKEN_LEN];
//     sensor_value_st data[UNIT_TYPE_NBR_OF];
//     //bool        updated;
// } zzz;




// #define SENSOR_NBR_OF_SAVED_VALUES  8

// typedef struct 
// {
//     float value[SENSOR_NBR_OF_SAVED_VALUES];
//     uint8_t next_indx;
//     uint32_t next_save;
// } sensor_st;


void sensor_initialize(void);

void sensor_clear(uint8_t sindx);

void sensor_clear_all(void);

void sensor_tft_clear_all(void);

bool sensor_tft_add_one(char *sensp, char sensu);

void sensor_tft_print_all(void);

bool sensor_first_tft(void);

bool sensor_next_tft(void);

sens_tft_et sensor_get_tft_value(float *fval, char *label);

value_type_et sensor_get_tft_value_type_indx(void);


void sensor_clear_all_rep(void);

int16_t sensor_add_new_rep(char *name,  uint32_t ival_min);

void sensor_add_rep_param(uint8_t rep_indx, char *sensp, char sensu);

void sensor_print_all_rep(void);

void sensor_print(uint8_t sindx);

void sensor_process_msg(uint8_t nbr_fields);

int16_t sensor_find_label(char *label);

int16_t sensor_find_my_sensor(uint8_t sindx);

float sensor_get_value(uint8_t sindx, uint8_t vindx);

char *sensor_get_label(uint8_t sindx);

char *sensor_get_value_label(value_type_et value_type);

bool sensor_get_updated(uint8_t sindx);

#endif