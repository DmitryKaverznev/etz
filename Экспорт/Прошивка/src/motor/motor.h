#pragma once

#include <AccelStepper.h>
#include <stdint.h>

#define MotorA_Enable   
#define MotorB_Enable


#define Motor_StepsPerRev 200
#define Motor_Microstepping 4
#define Motor_Mode Motor_ModeStep_div4
#define Motor_MicroStepsPerRev (Motor_StepsPerRev * Motor_Microstepping)
#define Motor_DegToSteps(degrees) ((degrees * (Motor_MicroStepsPerRev / 360.0)))

#define Motor_Wheel 17.75
#define Motor_MillimetersToDeg(ms) (((ms) * 360.0) / (2 * PI * Motor_Wheel))
#define Motor_MillimetersToSteps(ms) (Motor_DegToSteps(Motor_MillimetersToDeg(ms)))


#define Motor_Speed           Motor_DegToSteps(150)
#define Motor_SpeedMax        Motor_Speed * 2
#define Motor_Acceleration    Motor_Speed / 2

enum Motor_ModeStep {
    Motor_ModeStep_Full,
    Motor_ModeStep_div2,
    Motor_ModeStep_div4,
    Motor_ModeStep_div8,
    Motor_ModeStep_div16
};

namespace motor {
    void init();
    void step_setup(Motor_ModeStep mode, uint16_t pin_MS1, uint16_t pin_MS2, uint16_t pin_MS3);
    void update_motor();
    void move(long relative);

    #ifdef MotorA_Enable
        extern AccelStepper _motorA;
    #endif

    #ifdef MotorB_Enable
        extern AccelStepper _motorB;
    #endif
}; // namespace motor
