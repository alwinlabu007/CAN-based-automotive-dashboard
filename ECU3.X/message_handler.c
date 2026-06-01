#include <xc.h>
#include <string.h>
#include "message_handler.h"
#include "msg_id.h"
#include "can.h"
#include "clcd.h"
#include "uart.h"


volatile unsigned char led_state = LED_OFF, status = e_ind_off;
extern volatile unsigned int blink_count;

void handle_speed_data(uint8_t *data, uint8_t len)
{
    //Implement the speed function
    
    clcd_putch(((data[0] / 10) % 10) + '0', LINE2(5));
    clcd_putch((data[0] % 10) + '0', LINE2(6));
}

void handle_gear_data(uint8_t *data, uint8_t len) 
{
    //Implement the gear function
   
    if(data[0] == 'C')
    {
        clcd_putch('C', LINE2(0));
        clcd_putch('_', LINE2(1));
    }
    else
    {
        clcd_putch('G', LINE2(0));
        clcd_putch(data[0], LINE2(1));
    }
}

void handle_rpm_data(uint8_t *data, uint8_t len) 
{
    //Implement the rpm function
    uint16_t rpm = ((uint16_t)data[0] << 8) | data[1];

    clcd_putch(((rpm / 1000) % 10) + '0', LINE2(9));
    clcd_putch(((rpm / 100)  % 10) + '0', LINE2(10));
    clcd_putch(((rpm / 10)   % 10) + '0', LINE2(11));
    clcd_putch( (rpm % 10)         + '0', LINE2(12));
}

void handle_engine_temp_data(uint8_t *data, uint8_t len) 
{
    //Implement the temperature function
}

void handle_indicator_data(uint8_t *data, uint8_t len) 
{
    
    //Implement the indicator function
    status = data[0];

    if(data[0] == e_ind_left)
        clcd_putch('<', LINE2(14));
    else if(data[0] == e_ind_right)
        clcd_putch('>', LINE2(14));
    else
    {
        clcd_putch('-', LINE2(14));
        led_state = LED_OFF;        // ensure LEDs are off when indicator is off
    }
}

    //process the CAN bus data
    uint16_t msg_id;
    uint8_t data[8];
    uint8_t len;

void process_canbus_data() 
{  
    can_receive(&msg_id, data, &len);
    
    if (len == 0) 
    {
        return;
    }   // nothing new, skip the switch

    if(status == e_ind_left)
    {
        RIGHT_IND_OFF();
        if(blink_count < 10000)
            LEFT_IND_ON();
        else if(blink_count < 20000)
            LEFT_IND_OFF();
        else
            blink_count = 0;
    }
    else if(status == e_ind_right)
    {
        LEFT_IND_OFF();
        if(blink_count < 10000)
            RIGHT_IND_ON();
        else if(blink_count < 20000)
            RIGHT_IND_OFF();
        else
            blink_count = 0;
    }
    else
    {
        LEFT_IND_OFF();
        RIGHT_IND_OFF();
        blink_count = 0;
    }
//    puts("RX ID: 0x");
//    putch((msg_id >> 4) & 0xF);
//    putch(msg_id & 0xF);

//    if(msg_id == RPM_MSG_ID)
//    {
//        uint16_t rpm = ((uint16_t)data[0] << 8) | data[1];
//        puts(" RPM: ");
//        putch(((rpm / 1000) % 10) + '0');
//        putch(((rpm / 100)  % 10) + '0');
//        putch(((rpm / 10)   % 10) + '0');
//        putch( (rpm % 10)         + '0');
//    }
//    else
//    {
//        puts(" D0: ");
//        putch(data[0]);   //for gear and speed (0-99)
//    }

//    puts("\r\n");
    
    switch(msg_id)
    {
        case SPEED_MSG_ID: 
            handle_speed_data(data, len);
            break;
        case GEAR_MSG_ID:
            handle_gear_data(data, len);
            break;
        case RPM_MSG_ID:
            handle_rpm_data(data, len);
            break;
        case INDICATOR_MSG_ID:
            handle_indicator_data(data, len);
            break;
    }          
}


