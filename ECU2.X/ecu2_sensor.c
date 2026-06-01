/*
 * File:   ecu2_sensor.c
 * Author: alwin
 *
 * Created on 15 April, 2026, 9:45 AM
 */

#include "ecu2_sensor.h"
#include "adc.h"
#include "can.h"
#include "msg_id.h"
#include "uart.h"
#include "digital_keypad.h"

//volatile IndicatorStatus prev_ind_status = e_ind_off;
//volatile IndicatorStatus cur_ind_status  = e_ind_off;

uint16_t get_rpm()
{
    uint16_t value_adc = (read_adc(RPM_ADC_CHANNEL) * 6000UL / 1023);
    return value_adc;
}

uint16_t get_engine_temp()
{
    //Implement the engine temperature function
}

IndicatorStatus process_indicator()
{
    static IndicatorStatus ind_status = e_ind_off;
    //static IndicatorStatus indicator = e_ind_off;
    unsigned char key = read_digital_keypad(STATE_CHANGE);
    
    //Implement the indicator function
    if(key == SWITCH1)        
            ind_status = e_ind_left;       
    else if(key == SWITCH2)        
            ind_status = e_ind_off;       
    else if(key == SWITCH3)      
            ind_status = e_ind_right; 
    
    return ind_status;
}
