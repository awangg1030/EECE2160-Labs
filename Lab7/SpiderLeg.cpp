
/**
 * @file   SpiderLeg.cpp
 * @Author Richard, Modified by: John Kimani (j.kimani@northeastern.edu)
 * @date   Modified on: 11/01/2025
 * @brief  Process a spider leg with 3 joints: Hip, Knee, and Ankle
 *
 * Contains a SpiderLeg class that provides functions to operate
 * on the various legs on the Terasic Spider robot
 */
#include <cassert>
#include "SpiderLeg.h"

/**
 *  Constructor initializes 3 dynamic motor objects for the Leg
 */
SpiderLeg::SpiderLeg(MMap* mmio, int Joint0_MotorID,int Joint1_MotorID,int Joint2_MotorID)
{
	m_szMotor[0] = new Motor(mmio, Joint0_MotorID);
	m_szMotor[1] = new Motor(mmio, Joint1_MotorID);
	m_szMotor[2] = new Motor(mmio, Joint2_MotorID);
}

/**
 * Delete the 3 dynamic motor objects for the Leg
 */
SpiderLeg::~SpiderLeg() {
	for(int i=0;i<JOINT_NUM;i++){
		delete m_szMotor[i];
	}
}

/**
 * Reset the 3 joints on the Leg
 */
void SpiderLeg::Reset(void) {
    // Reset all three motors
    for (int i = 0; i < JOINT_NUM; i++)
    {
        m_szMotor[i]->Reset();
    }
}

/* Function moves one joint of the leg to the given angle.
 * JointID is the joint to move (Hip, Knee, or Ankle).
 * fAngle is the angle to move to, from -90 to 90 degrees.
 */
void SpiderLeg::MoveJoint(JOINT_ID JointID, float fAngle){

    // Move the selected joint
    if (JointID >= Hip && JointID < JOINT_NUM)
    {
        m_szMotor[JointID]->Move(fAngle);
    }
}

/* Function checks if all three joints of the leg are ready.
 * Returns true only when every motor has finished moving, false otherwise.
 */
bool SpiderLeg::IsReady(void){

    // Check if any motor is still moving
    for (int i = 0; i < JOINT_NUM; i++)
    {
        if (!m_szMotor[i]->IsReady())
        {
            return false;
        }
    }

    return true;
}

/* Function returns the current angle of one joint.
 * JointID is the joint to check (Hip, Knee, or Ankle).
 * Returns the joint's angle, or 0.0 if the joint ID is invalid.
 */
float SpiderLeg::GetfAngle(JOINT_ID JointID)
{
    // Return the angle of the selected joint
    if (JointID >= Hip && JointID < JOINT_NUM)
    {
        return m_szMotor[JointID]->GetfAngle();
    }

    return 0.0;
}

/* Function sets the speed of one joint.
 * JointID is the joint to change (Hip, Knee, or Ankle).
 * Speed is a number from 0 (slowest) to 100 (fastest).
 */
void SpiderLeg::SetSpeed(JOINT_ID JointID, int Speed)
{
    // Set speed for the selected joint
    if (JointID >= Hip && JointID < JOINT_NUM)
    {
        m_szMotor[JointID]->SetSpeed(Speed);
    }
}

/* Function returns the speed of one joint.
 * JointID is the joint to check (Hip, Knee, or Ankle).
 * Returns the joint's delay in clock cycles, or 0 if the joint ID is invalid.
 */
uint32_t SpiderLeg::GetSpeed(JOINT_ID JointID)
{
    // Return the speed of the selected joint
    if (JointID >= Hip && JointID < JOINT_NUM)
    {
        return m_szMotor[JointID]->GetSpeed();
    }

    return 0;
}
