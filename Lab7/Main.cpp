/*
 * Anthony Wang
 * Drew Bancroft
 * December 1, 2026
 * EECE 2160 Lab 07
 * This program tests one RC servo on the Spider robot.
 *
 * The user picks a motor ID (0-17), then the push buttons move that
 * servo in 15 degree steps:
 *   KEY0: decrease angle by 15 degrees
 *   KEY1: increase angle by 15 degrees
 *   SW0:  exit the program
 * The angle stays between -90 and 90 degrees.
 */

#include <stdio.h>
#include <stdint.h>
#include <unistd.h>
#include <string.h>
#include <time.h>
#include <iostream>
#include "MMap.h"
#include "Motor.h"
#include "LEDControl.h"

using namespace std;

int main(int argc, char *argv[]){

	cout << "\nProgram Starting...!" << endl;
	// Create necessary class objects
	MMap *m_map = new MMap();
	LEDControl *pio = new LEDControl(m_map);

    int motorID;

    cout << "Enter motor ID (0-17): ";
    cin >> motorID;

    if (cin.fail() || motorID < 0 || motorID > 17)
    {
        cout << "Invalid motor ID!" << endl;

        delete pio;
        delete m_map;
        return 1;
    }

	// Create the motor, the constructor sets it to 0 degrees at the slowest speed
    Motor *motor = new Motor(m_map, motorID);

	// Test the motor with the push buttons
    // angle tracks where the motor should be, starting at 0 degrees
    int angle = 0;

	// Save the starting button states so a press can be found as a change
    int oldKey0 = pio->ReadButton(0);
    int oldKey1 = pio->ReadButton(1);

    cout << "KEY0: Decrease angle by 15 degrees" << endl;
    cout << "KEY1: Increase angle by 15 degrees" << endl;
    cout << "SW0: Exit program" << endl;

	// Keep checking the buttons until SW0 is turned on
    while (pio->Read1Switch(0) == 0)
    {
        int key0 = pio->ReadButton(0);
        int key1 = pio->ReadButton(1);

        // Check if KEY0 is pressed
        if (key0 == 1 && oldKey0 == 0)
        {
            if (angle > -90 && motor->IsReady())
            {
                angle = angle - 15;
                motor->Move(angle);

                cout << "Current angle: " << angle << endl;
            }
        }

        // Check if KEY1 is pressed
        if (key1 == 1 && oldKey1 == 0)
        {
            if (angle < 90 && motor->IsReady())
            {
                angle = angle + 15;
                motor->Move(angle);

                cout << "Current angle: " << angle << endl;
            }
        }

		// Save the button states for the next check
        oldKey0 = key0;
        oldKey1 = key1;

        usleep(20000);
    }

	// Delete dynamic objects
	// Deleting the motor turns PWM signal off
	delete motor;
	delete pio;
	delete m_map;
	cout << "Terminating..." << endl;
	return 0;
}
