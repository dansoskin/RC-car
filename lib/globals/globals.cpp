#include <globals.h>

// DC motor on M2
AF_DCMotor dcmotor_left(3);
AF_DCMotor dcmotor_right(4);


void set_dcmotor_speed(MotorDirection dir, int speed)
{
    AF_DCMotor &dcmotor = (dir == MOTOR_LEFT) ? dcmotor_left : dcmotor_right;

    speed = constrain(speed, -255, 255); // Ensure speed is within valid range
    speed = -1 * speed; // Invert speed to match motor orientation
    
    if(speed < 0)
    {
        dcmotor.run(BACKWARD);
        dcmotor.setSpeed(-speed);
    }
    else if(speed > 0)
    {
        dcmotor.run(FORWARD);
        dcmotor.setSpeed(speed);
    }
    else
    {
        dcmotor.run(RELEASE);
    }
}