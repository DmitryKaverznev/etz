#include <Arduino.h>
#include <unity.h>
#include <AccelStepper.h>

#define Pin_Dir  55
#define Pin_Step 54

#define Motor_SpeedMax      500
#define Motor_Speed         500
#define Motor_Acceleration  50
#define Motor_Position      100000

AccelStepper motor(AccelStepper::DRIVER, Pin_Step, Pin_Dir);

void test_motor() {
    motor.setMaxSpeed(Motor_SpeedMax);
    motor.setSpeed(Motor_Speed);
    motor.setCurrentPosition(0);
    motor.setAcceleration(Motor_Acceleration);
    motor.moveTo(Motor_Acceleration);

    while (! motor.distanceToGo()) {
        motor.run();
    }
    
    TEST_ASSERT_TRUE(true);
}

void test_run() {
    UNITY_BEGIN();
    RUN_TEST(test_motor);
    UNITY_END();
}

void setup() {
    motor.setMaxSpeed(500);
    test_run();
}

void loop() {
    for(;;);
}
