#ifndef GLOBALS_H
#define GLOBALS_H

#include <Arduino.h>
#include <AFMotor.h>

typedef enum {MOTOR_LEFT, MOTOR_RIGHT} MotorDirection;

extern AF_DCMotor dcmotor_left, dcmotor_right;

void set_dcmotor_speed(MotorDirection dir, int speed);

#endif // GLOBALS_H