#include <Wire.h>
#include <I2C_eeprom.h>
#include "main.h"
#include "sensor.h"
#include "io.h"


#define EEPROM_ADDR 0x57
#define WIRE Wire1

#define NBR_OF_MY_SENSORS   SENSOR_NBR_OF
#define BYTES_PER_SENSOR    (16u)

extern my_sensor_st my_sensor[];

I2C_eeprom eeprom(EEPROM_ADDR, 4096, &WIRE);

typedef enum 
{
    EEPROM_ADDR_MAIN = 0x0000,
    EEPROM_ADDR_MY_SENSOR   = EEPROM_ADDR_MAIN + 0x0100,
    EEPROM_ADDR_SMS_REP     = EEPROM_ADDR_MY_SENSOR + 0x0200,
    EEPROM_ADDR_2,
    EEPROM_ADDR_3,
    EEPROM_ADDR_NBR_OF
} eeprom_addr_et;

typedef struct 
{
    bool    is_ok;
    uint16_t addr;
    uint8_t  buff[BYTES_PER_SENSOR];

} eeprom_st;

eeprom_st eep = {};

void eeprom_test(void);

void eeprom_initialize(void)
{
    WIRE.setSDA(PIN_I2C1_SDA);
    WIRE.setSCL(PIN_I2C1_SCL);

    WIRE.begin();
    if (eeprom.begin()) {
        eep.is_ok = true;
        eeprom_test();
        // eeprom.writeByte(100, 42);
        // uint8_t value = eeprom.readByte(100);
        // Serial.print("Value: ");
        // Serial.println(value);
    }      
    else{
        Serial.println("EEPROM not found!");
    }    
}

void eeprom_wr_one_sensor(uint8_t sindx)
{
    if(sindx < NBR_OF_MY_SENSORS)
    {
        eep.addr = EEPROM_ADDR_MY_SENSOR + (BYTES_PER_SENSOR * sindx );
        memset(eep.buff,0x00,BYTES_PER_SENSOR);
        strncpy((char*)eep.buff, my_sensor[sindx].label,BYTES_PER_SENSOR);
        eeprom.writeBlock(eep.addr, eep.buff, BYTES_PER_SENSOR);
    }
}

void eeprom_wr_all_sensors(void)
{
    for(uint8_t sindx = 0; sindx < NBR_OF_MY_SENSORS; sindx++)
    {
        eeprom_wr_one_sensor(sindx);
    }
}

void eeprom_rd_one_sensor(uint8_t sindx)
{
    if(sindx < NBR_OF_MY_SENSORS)
    {
        eep.addr = EEPROM_ADDR_MY_SENSOR + (BYTES_PER_SENSOR * sindx );
        // Serial.printf("Read addr: %x\n", eep.addr);
        memset(eep.buff,0x00,BYTES_PER_SENSOR);
        eeprom.readBlock(eep.addr, eep.buff, BYTES_PER_SENSOR);
        strncpy(my_sensor[sindx].label, (char*)eep.buff,BYTES_PER_SENSOR);
    }
}

void eeprom_rd_all_sensors(void)
{
    for(uint8_t sindx = 0; sindx < NBR_OF_MY_SENSORS; sindx++)
    {
        eeprom_rd_one_sensor(sindx);
    }
}

void eeprom_print_all(void)
{
    for(uint8_t sindx = 0; sindx < NBR_OF_MY_SENSORS; sindx++)
    {
        Serial.println(my_sensor[sindx].label);
    }
}

void eeprom_test(void)
{
    Serial.println("EEPROM Test:");
    Serial.println("Original data");
    eeprom_print_all();
    eeprom_wr_all_sensors();
    Serial.println("Updated data");
    eeprom_rd_all_sensors();
    eeprom_print_all();
    Serial.println("Test Completed");
    // Serial.println("");

}

