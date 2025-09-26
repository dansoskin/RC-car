#include <decode_packet.h>
#include <globals.h>
#include <avr/wdt.h>

void split_packet(String packet, String *arg1, String *arg2);

//! This module decodes packets in this format: "[char][arg1],[arg2]\n"

/**
 * @brief Function to decode incoming data from any sender (uart / server / whatever)
 * @param packet the packet that needs to be decoded
 * @param sender sender of the packet
 * @return void
 */
void decode_packet(String packet, int sender)
{
    Serial.print("Received: ");
    Serial.println(packet);

    String arg1 = "", arg2 = "";
    split_packet(packet.substring(1), &arg1, &arg2);

    String response = "";
    
    
    switch(packet[0])
    {
        case '-':
            Serial.println("Rebooting Arduino...");
            asm volatile ("jmp 0");

            // wdt_disable();
            // wdt_enable(WDTO_15MS);
            // while (1) {}
            break;

        case 'L':
            Serial.print("Setting left motor speed to ");
            Serial.println(arg1);
            set_dcmotor_speed(MOTOR_LEFT ,arg1.toInt());
            break;

        case 'R':
            Serial.print("Setting right motor speed to ");
            Serial.println(arg1);
            set_dcmotor_speed(MOTOR_RIGHT, arg1.toInt());
            break;

        case 'K':
        case 'k':
            Serial.println("Stopping motors");
            set_dcmotor_speed(MOTOR_LEFT, 0);
            set_dcmotor_speed(MOTOR_RIGHT, 0);
            break;

        
        default:
            Serial.println("unknown command");
            break;
    }

}


void split_packet(String packet, String *arg1, String *arg2)
{
    int index = 0, prev_index = 0;

    index = packet.indexOf(',', prev_index);
    if(index>0) //if found ","
    {
        *arg1 = packet.substring(prev_index, index);
        prev_index = index + 1;

        index = packet.indexOf('\n', prev_index);
        *arg2 = packet.substring(prev_index, index);
        prev_index = index + 1;
    }
    else  //no "," now check if theres \n and it means arg2 is empty
    {
        index = packet.indexOf('\n', prev_index);
        *arg1 = packet.substring(prev_index, index);
        prev_index = index + 1;
    }

    // Serial.println("arg1 = " + arg1);
    // Serial.println("arg2 = " + arg2);
}





