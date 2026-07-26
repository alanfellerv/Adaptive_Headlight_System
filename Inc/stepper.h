#ifndef STEPPER_H
#define STEPPER_H

void stepper_half_drive(int step);
void stepper_step_angle(int angle, int direction);
void Stepper_rotate(int angle);

#endif