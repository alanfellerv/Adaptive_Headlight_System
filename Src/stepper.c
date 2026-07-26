#include "globals.h"
#include "stepper.h"

int currentAngle = 0;

void stepper_half_drive(int step)
{
    switch(step)
    {
        case 0: IN=0x88; delay(2); break;
        case 1: IN=0xCC; delay(2); break;
        case 2: IN=0x44; delay(2); break;
        case 3: IN=0x66; delay(2); break;
        case 4: IN=0x22; delay(2); break;
        case 5: IN=0x33; delay(2); break;
        case 6: IN=0x11; delay(2); break;
        case 7: IN=0x99; delay(2); break;
    }
}

void stepper_step_angle(int angle,int direction)
{
    float anglepersequence = 0.703125;
    int numberofsequences = (int)(angle/anglepersequence);

    int seq,step;

    for(seq=0;seq<numberofsequences;seq++)
    {
        if(direction==0)
        {
            for(step=7;step>=0;step--)
                stepper_half_drive(step);
        }
        else
        {
            for(step=0;step<8;step++)
                stepper_half_drive(step);
        }
    }
}

void Stepper_rotate(int angle)
{
    int changeinangle = angle-currentAngle;

    if(changeinangle>0)
    {
        stepper_step_angle(changeinangle,0);
        currentAngle=angle;
    }
    else if(changeinangle<0)
    {
        changeinangle=-changeinangle;
        stepper_step_angle(changeinangle,1);
        currentAngle=angle;
    }
    else
    {
        IN=0x00;
    }
}