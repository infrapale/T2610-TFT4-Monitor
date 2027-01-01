#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <Arduino.h>

#include "main.h"
#include "io.h"
#include "cmd.h"
#include "msg.h"
#include "sensor.h"
// #include "cmd.h"
// #include "lte.h"
#include "atask.h"



cmd_st cmd = {0};


void cmd_test(void);

void cmd_rx_clear(void)
{
    memset(cmd.rx.buff, 0x00, sizeof(cmd.rx.buff));
    for (uint8_t i = 0; i< CMD_MAX_FIELDS; i++)
        cmd.rx.field[i] = cmd.rx.buff;
    cmd.rx.field_cnt = 0;
    cmd.rx.avail =false;
    cmd.rx.pos = 0;
}

void cmd_initialize(void)
{
    cmd_rx_clear();
    cmd_test();
}


uint8_t cmd_rx_split()
{
    uint8_t n   = 0;
    cmd.rx.field_cnt = 0;
    size_t len = strnlen(cmd.rx.buff, sizeof(cmd.rx.buff));
    if((cmd.rx.buff[0]=='<') && (cmd.rx.buff[len-1]=='>'))
    {
        uint8_t pos = 1;
        uint8_t state = 0;
        bool    not_done = true;
        cmd.rx.buff[len-1] = 0x00;
        while(not_done)
        {
            switch(state)
            {
                case 0:
                    cmd.rx.field[n] = &cmd.rx.buff[pos];
                    n++;
                    if(pos >= len-1) state = 40;
                    state = 10;
                    break;
                case 10:
                    if(cmd.rx.buff[pos] ==';')
                    {
                        cmd.rx.buff[pos] = 0x00;
                        state = 0;
                    } 
                    pos++;
                    if(pos >= len-1) state = 40;
                    break;
                 case 20:
                    cmd.rx.buff[pos] = 0x00;
                    if(pos < len-2) state = 0;
                    else state = 40;
                    break;
                 case 30:
                    state = 10;
                    break;
                 case 40:
                    cmd.rx.field_cnt = n;
                    not_done = false;
                    break;
             }
        }

    } else {
        Serial.println("Incorrect frame");
    }
    return n;
}

void cmd_rx_print(void)
{
    Serial.println(cmd.rx.buff);
    for(uint8_t i= 0; i < cmd.rx.field_cnt; i++)
    {
        Serial.printf("[%d] = |%s|\n", i, cmd.rx.field[i]);
    }
}

void cmd_rx_task(void)
{
    while (Serial.available()) {
        char c = Serial.read();
        //Serial.printf("%d: %02X %c\n", cmd.rx.pos, c, c);

        switch(c)
        {
            case '\r':
                break;
            case '\n':
                //terminate = true;
                cmd.rx.avail = true;
                cmd.rx.buff[cmd.rx.pos] = 0;
                break;
            default:
                if (cmd.rx.pos < CMD_RX_BUFF_LEN - 1) {
                    cmd.rx.buff[cmd.rx.pos++] = c;
                } else {
                    // overflow protection
                    cmd.rx.buff[CMD_RX_BUFF_LEN - 1] = 0;
                    Serial.println("Overflow!");
                    //rfm_rx_th.state = 100;
                }
                break;
        }

    }
    if(cmd.rx.avail)
    {
        io_led_flash(LED_INDX_YELLOW, BLINK_NORMAL, 20); 
        Serial.println(cmd.rx.buff);
        cmd.rx.avail = false;
        cmd.rx.pos = 0;
        cmd.rx.buff[0] = 0;
    }
}

char main_cmd[MAIN_CMD_NBR_OF][MAIN_CMD_LEN] =
{
    [MAIN_CMD_CONF]         = "conf",
    [MAIN_CMD_CLEAR_TFT]    = "clear tft",
    [MAIN_CMD_ADD_TFT]      = "add tft",
    [MAIN_CMD_SHOW_TFT]     = "show tft",
    [MAIN_CMD_CLEAR_REP]    = "clear rep",
    [MAIN_CMD_ADD_REP]      = "add rep",
    [MAIN_CMD_SHOW_REP]     = "show rep",
    [MAIN_CMD_CLEAR_MSG]    = "clear msg",
    [MAIN_CMD_ADD_MSG]      = "add msg",
    [MAIN_CMD_SHOW_MSG]     = "show msg",
    [MAIN_CMD_HELP]         = "help"
};

// <add tft;Outdoor1;T;Water;T;Indoor1;T;Indoor2;H;CO2;C>
void cmd_add_tft(void)
{
    uint8_t pos = 1;
    while( pos < cmd.rx.field_cnt - 1)
    {
        if (sensor_tft_add_one(cmd.rx.field[pos], cmd.rx.field[pos+1][0]))
            pos += 2;
        else 
            pos = cmd.rx.field_cnt;  // terminate
    }
}

void cmd_add_rep()
{
    uint8_t pos = 1;
    uint8_t err_cntr;
    uint32_t ival = msg_robust_atoi(cmd.rx.field[pos+1], &err_cntr, 0, 60000 );
    if(err_cntr == 0)
    {
        uint16_t rep_indx = sensor_add_new_rep(cmd.rx.field[pos], ival);
        pos += 2;
        while( pos < cmd.rx.field_cnt - 1)
        {
            sensor_add_rep_param(rep_indx, cmd.rx.field[pos], cmd.rx.field[pos+1][0]);
            pos += 2;
        }
    } else {
        Serial.println("Incorrect Interval");
    }

}


void cmd_process()
{
    uint8_t cindx = 0;
    int     match = -1;
    uint8_t cmd_indx = MAIN_CMD_HELP;

    while((cindx < MAIN_CMD_NBR_OF) && (match != 0))
    {
        match = strcmp(main_cmd[cindx], cmd.rx.field[0]);
        // Serial.printf("%d %s %d -", cindx, cmd.rx.field[0], match);
        if(match == 0) cmd_indx = cindx;
        cindx++;
    }
    // Serial.println();
    Serial.printf("Command %s\n",main_cmd[cmd_indx] );
    switch(cmd_indx)
    {
        case MAIN_CMD_CONF:
            break;
        case MAIN_CMD_CLEAR_TFT:
            sensor_tft_clear_all();
            break;
        case MAIN_CMD_ADD_TFT:
            cmd_add_tft();
            break;
        case MAIN_CMD_SHOW_TFT:
            sensor_tft_print_all();
            break;
        case MAIN_CMD_CLEAR_REP:
            sensor_clear_all_rep();
            break;
        case MAIN_CMD_ADD_REP:
            cmd_add_rep();
            break;
        case MAIN_CMD_SHOW_REP:
            sensor_print_all_rep();
            break;
        case MAIN_CMD_CLEAR_MSG:
            break;
        case MAIN_CMD_ADD_MSG:
            break;
        case MAIN_CMD_SHOW_MSG:
            break;
        case MAIN_CMD_HELP:
        default:
            break;

    }
}

void cmd_test(void)
{
    Serial.println("--- CMD Test ---");
    cmd_rx_clear();
    strncpy(cmd.rx.buff, "<clear tft>",CMD_RX_BUFF_LEN);
    cmd_rx_split(); 
    cmd_rx_print();
    cmd_process();
    cmd_rx_clear();
    
    strncpy(cmd.rx.buff, "<add tft;Tupa-r;T;MH1-r;T;KHH-r;T;Jaakaappi;T;CO2;C>",CMD_RX_BUFF_LEN);
    cmd_rx_split(); 
    cmd_rx_print();
    cmd_process();
    cmd_rx_clear();

    strncpy(cmd.rx.buff, "<add tft;Ulko-r;T;Piha1;T;>",CMD_RX_BUFF_LEN);
    cmd_rx_split(); 
    cmd_rx_print();
    cmd_process();
    cmd_rx_clear();

    strncpy(cmd.rx.buff, "<show tft>",CMD_RX_BUFF_LEN);
    cmd_rx_split(); 
    cmd_rx_print();
    cmd_process();
    cmd_rx_clear();
    
    strncpy(cmd.rx.buff, "<clear rep>",CMD_RX_BUFF_LEN);
    cmd_rx_split(); 
    cmd_rx_print();
    cmd_process();
    cmd_rx_clear();
     
    strncpy(cmd.rx.buff, "<add rep;Rep1;1440;Outdoor1;T;Water;T;Indoor1;T;Indoor2;H;CO2;C>",CMD_RX_BUFF_LEN );
    cmd_rx_print();
    cmd_rx_split();
    cmd_rx_print();
    cmd_process();

    strncpy(cmd.rx.buff, "<show rep>",CMD_RX_BUFF_LEN);
    cmd_rx_split(); 
    cmd_rx_print();
    cmd_process();
    cmd_rx_clear();
    
   
    Serial.println("--- CMD Test End ---");
    
}

