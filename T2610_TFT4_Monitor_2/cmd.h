/*
    cmd.h   USB Serial Command Interface
    Commands:
        Set Main Configuration:
            CONF;VillaAstrid
        Set my prioriy sensors:
            TFT;C;#          (clear all TFT settings)
            TFT;+;Outdoor1;T;Water;T;Indoor1;T;Indoor2;H;CO2;C  (add sensor and priority value for TFT display)

        SMS Reports and Commands
            SMS;REP;C;#        (clear all SMS settings)
            SMS;REP;C;Rep1
            SMS;REP;+;Rep1;24;Outdoor1;T;Water;T;Indoor1;T;Indoor2;H;CO2;C  (add sensor for SMS Reports)

            SMS;CMD;+;home;$;<...$...>
            SMS;CMD;+;pump;$;<...$...>




*/

#ifndef __CMD_H__
#define __CMD_H__

#define MSG_TAG_LEN     8
#define CMD_MAX_VALUES  8
#define CMD_FIELD_LEN   8
#define COMM_BUFF_LEN   80

// typedef enum
// {
//     COMM_INDX_0   = 0,
//     COMM_INDX_1,
//     COMM_INDX_2,
//     COMM_INDX_NBR_OF,
// } comm_indx_et;


// typedef enum 
// {
//     COMM_MSG_UNDEFINED = 0,
//     COMM_MSG_DATE_TIME,
//     COMM_MSG_RUUVI,
//     COMM_MSG_RFM_SENSOR,
//     COMM_MSG_X,
//     COMM_MSG_NBR_OF,
// } comm_msg_type_et;

typedef struct
{
    char tx_buff[COMM_BUFF_LEN];
    char rx_buff[COMM_BUFF_LEN];
    bool rx_avail;
} cmd_st;


typedef struct
{
    uint32_t    send_time_upate_at;
    uint8_t     nbr_values;
    char        field[CMD_MAX_VALUES][CMD_FIELD_LEN];
    comm_msg_type_et msg_type;
} ccmd_data_st;

// void comm_initialize(void);

// void comm_1_read(void);

#endif
