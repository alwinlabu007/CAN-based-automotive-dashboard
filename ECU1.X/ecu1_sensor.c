#include "ecu1_sensor.h"
#include "adc.h"
#include "can.h"
#include "msg_id.h"
#include "uart.h"
#include "digital_keypad.h"

unsigned char key;
unsigned char gears[10] = {'N', '1', '2', '3', '4', '5', 'R', 'C'};
unsigned char gear_pos = 0;

uint16_t get_speed()
{
    // Implement the speed function
    uint16_t value_adc = (read_adc(SPEED_ADC_CHANNEL) * 99UL / 1023);
    return value_adc;
}

unsigned char get_gear_pos()
{
    
        key = read_digital_keypad(STATE_CHANGE);
        
        //keypress logic
        if(key == GEAR_UP)
        {
            if(gear_pos == 7)
                gear_pos = 0;
            else if(gear_pos < MAX_GEAR)
                gear_pos++;     
        }
        else if(key == GEAR_DOWN)
        {
            if(gear_pos == 7)
                gear_pos = 0;
            else if(gear_pos > LOW_GEAR)
                gear_pos--;
        }
        else if(key == COLLISION)
        {
            gear_pos = 7;      
        }
        
        return gears[gear_pos];
}
