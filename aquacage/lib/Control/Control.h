#ifndef CONTROL_H
#define CONTROL_H

#include <Arduino.h>

// Initializes relays and PWM pins for control
void Control_Init();

// Turn aeration (submersible pump) on or off
void Control_SetAeration(bool state);

// Turn water circulation on or off
void Control_SetCirculation(bool state);

// Turn cooling fan/motor on or off
void Control_SetFan(bool state);

// Turn movement motor on or off
void Control_SetMotor(bool state);

// Trigger feeding mechanism for a specific duration
void Control_TriggerFeeding(uint32_t duration_ms);

#endif // CONTROL_H
