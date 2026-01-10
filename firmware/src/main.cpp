#include <Arduino.h>
#include "motor/motor.h"

void setup() {
    
    motor::init();
    motor::move(Motor_MillimetersToSteps(200));
}

void loop() {
    motor::update_motor();
}


