#include <intrins.h>

#include "globals.h"
#include "stepper.h"
#include "ultrasonic.h"

int angle = 0;

void send_pulse(void)
{
    TH0 = 0x00;
    TL0 = 0x00;

    trig = 0;

    trig = 1;

    _nop_(); _nop_(); _nop_(); _nop_(); _nop_();
    _nop_(); _nop_(); _nop_(); _nop_(); _nop_();

    trig = 0;
}

void get_range(void)
{
    static float range_sum = 0;
    static int counter = 0;

    float range;
    float range_avg;
    int timerval;

    send_pulse();

    while(INT0==0);
    while(INT0==1);

    timerval = TH0;
    timerval = (timerval<<8) | TL0;

    TH0 = 0xFF;
    TL0 = 0xFF;

    if(timerval < 35000)
        range = timerval/59;
    else
        range = 0;

    range_sum += range;
    counter++;

    if(counter==20)
    {
        range_avg = range_sum/20;

        angle = (range_avg-7)*22;

        if(angle>45)
            Stepper_rotate(45);
        else if(angle<-45)
            Stepper_rotate(-45);
        else
            Stepper_rotate(angle);

        counter=0;
        range_sum=0;
    }
}