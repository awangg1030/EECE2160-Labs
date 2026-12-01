/*
 * Anthony Wang
 * Drew Bancroft
 * December 1, 2026
 * EECE 2160 Lab 07
 * This program moves one leg of the Spider robot through a step.
 *
 * The user picks a leg (0-5), then the leg's three joints move one at a
 * time at the slowest speed:
 *   1. lift the leg (knee, then ankle)
 *   2. swing the leg forward (hip)
 *   3. lower the leg (knee, then ankle)
 *   4. bring the hip back to the starting position
 * Each move waits until all three motors are ready before the next one.
 */

#include <iostream>
#include <unistd.h>
#include "MMap.h"
#include "SpiderLeg.h"

using namespace std;

/* Function waits until all three motors on the leg are ready.
 * leg is the leg to check.
 * Returns true once the leg is ready, or false if it is still not ready
 * after about 10 seconds (500 checks, 20 ms apart).
 */
bool waitForLeg(SpiderLeg *leg)
{
    // Check the leg every 20 ms, giving up after 500 tries
    for (int i = 0; i < 500; i++)
    {
        if (leg->IsReady())
        {
            return true;
        }

        usleep(20000);
    }

    cout << "Motor is not ready!" << endl;
    return false;
}

// Function asks the user for a leg, then moves that leg through one step.
int main()
{
    cout << "\nProgram Starting...!" << endl;

    // Map the FPGA registers
    MMap *m_map = new MMap();

    // Ask the user which leg to move
    int legID;

    // Stop if the input isn't a number or is out of range
    cout << "Enter leg number (0-5): ";
    cin >> legID;

    if (cin.fail() || legID < 0 || legID > 5)
    {
        cout << "Invalid leg number!" << endl;
        delete m_map;
        return 1;
    }

    // Get the motor IDs for the selected leg
    // Each leg uses three motors in a row: hip, knee, then ankle
    // (leg 0 = motors 0-2, leg 1 = motors 3-5, and so on)
    int hipID = legID * 3;
    int kneeID = hipID + 1;
    int ankleID = hipID + 2;

     // Create the leg, which creates its three motors at 0 degrees
    SpiderLeg *leg = new SpiderLeg(m_map, hipID, kneeID, ankleID);

    // Set all motors to the slowest speed
    leg->SetSpeed(SpiderLeg::Hip, 0);
    leg->SetSpeed(SpiderLeg::Knee, 0);
    leg->SetSpeed(SpiderLeg::Ankle, 0);

    // Wait for the motors to reach 0 degrees before starting
    if (!waitForLeg(leg))
    {
        delete leg;
        delete m_map;
        return 1;
    }

    cout << "Starting leg movement..." << endl;

    // Lift the leg
    // Raise the knee first, and wait for it to finish
    leg->MoveJoint(SpiderLeg::Knee, 15);

    if (!waitForLeg(leg))
    {
        delete leg;
        delete m_map;
        return 1;
    }

    // Then raise the ankle
    leg->MoveJoint(SpiderLeg::Ankle, 15);

    if (!waitForLeg(leg))
    {
        delete leg;
        delete m_map;
        return 1;
    }

    // Move the leg forward
    // Swing the hip forward while the leg is lifted
    leg->MoveJoint(SpiderLeg::Hip, 15);

    if (!waitForLeg(leg))
    {
        delete leg;
        delete m_map;
        return 1;
    }

    // Lower the leg
    // Bring the knee back down first
    leg->MoveJoint(SpiderLeg::Knee, 0);

    if (!waitForLeg(leg))
    {
        delete leg;
        delete m_map;
        return 1;
    }

    // Then bring the ankle back down
    leg->MoveJoint(SpiderLeg::Ankle, 0);

    if (!waitForLeg(leg))
    {
        delete leg;
        delete m_map;
        return 1;
    }

    // Return the leg to the starting position
    // Swing the hip back to 0 degrees with the leg down
    leg->MoveJoint(SpiderLeg::Hip, 0);

    if (!waitForLeg(leg))
    {
        delete leg;
        delete m_map;
        return 1;
    }

    cout << "Movement completed!" << endl;

    // Delete dynamic objects
    // Deleting the leg deletes its three motors and turns their PWM signals off
    delete leg;
    delete m_map;

    cout << "Terminating..." << endl;

    return 0;
}
