#include <Arduino.h>
#include <AccelStepper.h>
#include "motor.h"

#ifdef MotorA_Enable
    #define MotorA_Pin_Dir  55
    #define MotorA_Pin_Step 54
    #define MotorA_Pin_MS1  62
    #define MotorA_Pin_MS2  60
    #define MotorA_Pin_MS3  58

    AccelStepper motor::_motorA(AccelStepper::DRIVER,
    MotorA_Pin_Step, MotorA_Pin_Dir);

    #if MotorA_Pin_Dir == 0 || MotorA_Pin_Step == 0
        #error "Пины для Мотора A не определены"
    #endif

    #if MotorA_Pin_MS1 == 0 || MotorA_Pin_MS2 == 0 || MotorA_Pin_MS3 == 0
        #error "Пины настроек мотора A не определены"
    #endif
#endif

#ifdef MotorB_Enable
    #define MotorB_Pin_Dir  32
    #define MotorB_Pin_Step 34
    #define MotorB_Pin_MS1  44
    #define MotorB_Pin_MS2  42
    #define MotorB_Pin_MS3  40

    AccelStepper motor::_motorB(AccelStepper::DRIVER,
    MotorB_Pin_Step, MotorB_Pin_Dir);

    #if MotorB_Pin_Dir == 0 || MotorB_Pin_Step == 0
        #error "Пины для Мотора B не определены"
    #endif

    #if defined(MotorB_Enable) && (MotorB_Pin_MS1 == 0 || MotorB_Pin_MS2 == 0 || MotorB_Pin_MS3 == 0)
        #error "Пины настроек мотора B не определены"
    #endif
#endif

void motor::init() {
#ifdef MotorA_Enable
    step_setup(Motor_Mode, MotorA_Pin_MS1, MotorA_Pin_MS2, MotorA_Pin_MS3);
    _motorA.setMaxSpeed(Motor_SpeedMax);
    _motorA.setSpeed(Motor_Speed);
    _motorA.setAcceleration(Motor_Acceleration);
#endif
#ifdef MotorB_Enable
    step_setup(Motor_Mode, MotorB_Pin_MS1, MotorB_Pin_MS2, MotorB_Pin_MS3);
    _motorB.setMaxSpeed(Motor_SpeedMax);
    _motorB.setSpeed(Motor_Speed);
    _motorB.setAcceleration(Motor_Acceleration);
#endif
}

void motor::update_motor() {
#ifdef MotorA_Enable
    _motorA.run();
#endif
#ifdef MotorB_Enable
    _motorB.run();
#endif
}

void motor::step_setup(Motor_ModeStep mode, uint16_t pin_MS1, uint16_t pin_MS2, uint16_t pin_MS3) {
    pinMode(pin_MS1, OUTPUT);
    pinMode(pin_MS2, OUTPUT);
    pinMode(pin_MS3, OUTPUT);

    const bool states[5][3] = {
        {LOW,  LOW,  LOW},
        {HIGH, LOW,  LOW},
        {LOW,  HIGH, LOW},
        {HIGH, HIGH, LOW},
        {HIGH, HIGH, HIGH}
    };

    if (mode <= Motor_ModeStep_div16) {
        digitalWrite(pin_MS1, states[mode][0]);
        digitalWrite(pin_MS2, states[mode][1]);
        digitalWrite(pin_MS3, states[mode][2]);
    }
}

void motor::move(long relative) {
#ifdef MotorA_Enable
    _motorA.move(relative);
#endif
#ifdef MotorB_Enable
    _motorB.move(-relative);
#endif
}
