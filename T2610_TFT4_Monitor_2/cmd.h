/*
    cmd.h   USB Serial Command Interface
    Commands:
        Set Main Configuration:
            <conf;VillaAstrid;/
        Set my prioriy sensors:
            <clear tft;#>        (clear all TFT settings)
            <add tft;Outdoor1;T;Water;T;Indoor1;T;Indoor2;H;CO2;C> (add sensor and priority value for TFT display)

        SMS Reports and Commands
            <clear rep;#>        (clear all SMS settings)
            <clear rep;Rep1>
            <add rep;Rep1;24;Outdoor1;T;Water;T;Indoor1;T;Indoor2;H;CO2;C>  (add sensor for SMS Reports)
            <show rep;Rep1>
            <add msg;home;$;...$...>
            <add msg;pump_60;$;...$...>

 


*/

#ifndef __CMD_H__
#define __CMD_H__

#define MSG_TAG_LEN         8
#define CMD_MAX_FIELDS      32
#define CMD_FIELD_LEN       8
#define CMD_RX_BUFF_LEN     240
#define CMD_TX_BUFF_LEN     80
#define MAIN_CMD_LEN        20

typedef enum
{
    MAIN_CMD_CONF = 0,
    MAIN_CMD_CLEAR_TFT,
    MAIN_CMD_ADD_TFT,
    MAIN_CMD_SHOW_TFT,
    MAIN_CMD_CLEAR_REP,
    MAIN_CMD_ADD_REP,
    MAIN_CMD_SHOW_REP,
    MAIN_CMD_CLEAR_MSG,
    MAIN_CMD_ADD_MSG,
    MAIN_CMD_SHOW_MSG,
    MAIN_CMD_HELP,
    MAIN_CMD_NBR_OF
} cmd_main_et;
        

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
    char buff[CMD_RX_BUFF_LEN];
    char *field[CMD_MAX_FIELDS];
    bool avail;
    uint8_t pos; 
    uint8_t field_cnt;
} cmd_rx_st;

typedef struct
{
    char buff[CMD_TX_BUFF_LEN]; 
} cmd_tx_st;



typedef struct
{
    cmd_rx_st rx;
    cmd_tx_st tx;
} cmd_st;


typedef struct
{
    // uint32_t    send_time_upate_at;
    // uint8_t     nbr_values;
    // char        field[CMD_MAX_VALUES][CMD_FIELD_LEN];
    // comm_msg_type_et msg_type;
} ccmd_data_st;

void cmd_initialize(void);

#endif
