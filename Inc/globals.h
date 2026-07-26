#ifndef GLOBALS_H
#define GLOBALS_H

#include <reg51.h>

#define IN P2

sbit led1 = P3^6;
sbit led2 = P3^7;
sbit ldrs = P3^5;
sbit trig = P3^4;
sbit echo = P3^2;

extern int currentAngle;
extern int angle;

void delay(unsigned char us);

#endif