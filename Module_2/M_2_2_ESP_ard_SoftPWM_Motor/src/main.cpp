#include <Arduino.h>
#include <MotorEngine.h>

MotorEngine motorEngine;

void setup()
{
  motorEngine.Init();
}

void loop()
{
  uint32_t currentTime = micros();
  motorEngine.Update(currentTime);
}