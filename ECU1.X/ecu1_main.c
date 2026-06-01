#include "adc.h"
#include "can.h"
#include "ecu1_sensor.h"
#include "msg_id.h"
#include "uart.h"
#include "digital_keypad.h"
#define _XTAL_FREQ 20000000UL



int main()
{
    //Call the functions
    init_adc();
    init_digital_keypad();
    init_can();
    init_uart();
    
    //unsigned char speed[3];
    
    while(1)
    {
        unsigned char gear = get_gear_pos();
        uint8_t speed_val = (uint8_t)get_speed();
        
        /* CAN Transmit: Gear */          
        can_transmit(GEAR_MSG_ID, &gear, 1);
        __delay_us(1000);

        /* CAN Transmit: Speed */
        can_transmit(SPEED_MSG_ID, &speed_val, 1);
        __delay_us(1000);
        
        
        /*
        puts("Gear: ");
        putch(gear);
        
        speed[0] = ((speed_val / 10) % 10) + '0';
        speed[1] = (speed_val % 10) + '0';
        speed[2] = '\0';
        
        puts(" Speed: ");
        puts(speed);
        puts("\r\n");
        */
    }
    
}

