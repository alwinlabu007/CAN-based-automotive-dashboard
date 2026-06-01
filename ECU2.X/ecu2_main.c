#include "ecu2_sensor.h"
#include "adc.h"
#include "can.h"
#include "msg_id.h"
#include "uart.h"
#define _XTAL_FREQ 20000000UL


int main()
{
    //call the functions
    init_adc();
    init_digital_keypad();
    init_can();
    init_uart();
    
    
    while(1)
    {
        uint16_t rpm_val = get_rpm();
        IndicatorStatus ind = process_indicator();
        
        // CAN Transmit: RPM 
        uint8_t rpm_data[2];
        rpm_data[0] = (rpm_val >> 8) & 0xFF;
        rpm_data[1] =  rpm_val       & 0xFF;
        can_transmit(RPM_MSG_ID, rpm_data, 2);
        __delay_us(1000);
        
        
        // CAN Transmit: Indicator ? only on state change
        

        uint8_t ind_data = (uint8_t)ind;
        can_transmit(INDICATOR_MSG_ID, &ind_data, 1);
        __delay_us(1000);
    }
}
