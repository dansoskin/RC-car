
/*
   -- Adam RC car --
   
   This source code of graphical user interface 
   has been generated automatically by RemoteXY editor.
   To compile this code using RemoteXY library 3.1.13 or later version 
   download by link http://remotexy.com/en/library/
   To connect using RemoteXY mobile app by link http://remotexy.com/en/download/                   
     - for ANDROID 4.15.01 or later version;
     - for iOS 1.12.1 or later version;
    
   This source code is free software; you can redistribute it and/or
   modify it under the terms of the GNU Lesser General Public
   License as published by the Free Software Foundation; either
   version 2.1 of the License, or (at your option) any later version.    
*/

//////////////////////////////////////////////
//        RemoteXY include library          //
//////////////////////////////////////////////

// you can enable debug logging to Serial at 115200
//#define REMOTEXY__DEBUGLOG    

// RemoteXY select connection mode and include library 
#define REMOTEXY_MODE__SOFTSERIAL

#include <SoftwareSerial.h>

// RemoteXY connection settings 
#define REMOTEXY_SERIAL_RX A0
#define REMOTEXY_SERIAL_TX A1
// #define REMOTEXY_SERIAL_SPEED 19200


#include <RemoteXY.h>

// RemoteXY GUI configuration  
#pragma pack(push, 1)  
uint8_t RemoteXY_CONF[] =   // 96 bytes
  { 255,4,0,42,0,89,0,19,0,0,0,0,29,2,106,200,200,84,1,1,
  5,0,4,3,21,61,11,7,16,17,64,128,2,26,5,16,111,76,76,133,
  11,62,62,32,2,26,31,67,1,89,104,15,74,1,51,10,69,2,26,21,
  67,4,4,98,11,19,26,75,4,68,2,26,21,2,70,21,33,10,13,17,
  83,9,0,2,26,31,31,70,108,105,112,0,79,70,70,0 };
  
// this structure defines all the variables and events of your control interface 
struct {

    // input variables
  int8_t slider_01; // from 0 to 100
  int8_t joystick_01_x; // from -100 to 100
  int8_t joystick_01_y; // from -100 to 100
  uint8_t switch_01; // =1 if switch ON and =0 if OFF, from 0 to 1

    // output variables
  char value_02[21]; // string UTF8 end zero
  char value_03[21]; // string UTF8 end zero

    // other variable
  uint8_t connect_flag;  // =1 if wire connected, else =0

} RemoteXY;   
#pragma pack(pop)
 
/////////////////////////////////////////////
//           END RemoteXY include          //
/////////////////////////////////////////////

#include <Arduino.h>
#include <AFMotor.h>
#include <decode_packet.h>
#include <globals.h>

void uart_listener();
void communication_handler();

#define REMOTEXY_SERIAL_SPEED 38400

uint32_t loop_timer = 0;




void setup() 
{
 	RemoteXY_Init (); 
 	Serial.begin(115200);
	pinMode(LED_BUILTIN, OUTPUT);
	Serial.println("Starting Arduino...");

	RemoteXY.slider_01 = 100; // Default to full speed
  
  
}

void loop() 
{ 
  	RemoteXY_Handler ();
	communication_handler();
	
	uart_listener();
  
  	if(millis() - loop_timer > 100)
	{
		loop_timer = millis();
		digitalWrite(LED_BUILTIN, !digitalRead(LED_BUILTIN));
	}


}

#define MAX_TURN 220
#define MAX_THROTTLE 255

void communication_handler()
{
	static uint32_t loop_timer = 0;

	if(RemoteXY.connect_flag)
	{
		if(millis() - loop_timer > 50)
		{
		
			Serial.print("data: ");
			Serial.print(RemoteXY.joystick_01_x);
			Serial.print(" , ");
			Serial.print(RemoteXY.joystick_01_y);
			Serial.print(" , ");
			Serial.println(RemoteXY.slider_01);

			int turn = map(RemoteXY.joystick_01_x, -100, 100, 
													-MAX_TURN, MAX_TURN);
    		turn = constrain(turn, -MAX_TURN, MAX_TURN);

			int throttle = map(RemoteXY.joystick_01_y, -100, 100, 
													-MAX_THROTTLE, MAX_THROTTLE);
    		throttle = constrain(throttle, -MAX_THROTTLE, MAX_THROTTLE);
			if(RemoteXY.switch_01)
			{
				throttle = -throttle;
				// turn = -turn;
			}

			int left_motor_command = throttle + turn;
			int right_motor_command = throttle - turn;

			left_motor_command = constrain(left_motor_command, -255, 255);
			right_motor_command = constrain(right_motor_command, -255, 255);

    		int movement_percentage = RemoteXY.slider_01;
			
			left_motor_command = left_motor_command * movement_percentage / 100;
    		right_motor_command = right_motor_command * movement_percentage / 100;

			Serial.print(left_motor_command);
			Serial.print(" , ");
			Serial.println(right_motor_command);
			Serial.println("**");
			
			// Update output variables
			// RemoteXY.value_01 = RemoteXY.slider_01;
			snprintf(RemoteXY.value_02, sizeof(RemoteXY.value_02), 
				"%d, %d", left_motor_command, right_motor_command);
			snprintf(RemoteXY.value_03, sizeof(RemoteXY.value_03),
				"ping: %lu", millis() / 1000);

			if(abs(left_motor_command) < 5)
				left_motor_command = 0;
			if(abs(right_motor_command) < 5)
				right_motor_command = 0;

			set_dcmotor_speed(MOTOR_LEFT, left_motor_command);
			set_dcmotor_speed(MOTOR_RIGHT, right_motor_command);




			loop_timer = millis();
		}
	}
	else
	{
		if(millis() - loop_timer > 1000)
		{
			loop_timer = millis();
			Serial.println("Waiting for connection...");
		}
	}
		
	
}

void uart_listener()
{
	if(Serial.available())
	{
		String st = Serial.readStringUntil('\n');
		st.trim();

		// Serial.print("BT>> ");
		// Serial.println(st);

		// softwarebt.println(st); // Forward to software serial if needed
		decode_packet(st, 0); // 0 is a placeholder for sender ID, not used in this example
	}
}
