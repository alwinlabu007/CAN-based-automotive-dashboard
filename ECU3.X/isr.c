#include <xc.h>

volatile unsigned int blink_count = 0;

void __interrupt() isr() 
{
    if(TMR0IF == 1)
    {
        if(blink_count++ == 20000)
        {
            blink_count = 0;
        }     
        TMR0IF = 0;
    }
}