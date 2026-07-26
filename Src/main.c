#include "globals.h"
#include "stepper.h"
#include "ultrasonic.h"

void delay(unsigned char us)
{
    unsigned char r,s;

    for(r=0;r<us;r++)
        for(s=0;s<249;s++);
}

void ldr(void)
{
    if(ldrs==1)
    {
        led1=0;
        led2=0;

        get_range();

        delay(10);
    }
    else
    {
        led1=1;
        led2=1;

        Stepper_rotate(0);

        delay(10);
    }
}

void main(void)
{
    TMOD = 0x09;
    TR0 = 1;

    TH0 = 0x00;
    TL0 = 0x00;

    echo = 1;

    while(1)
    {
        ldr();
    }
}