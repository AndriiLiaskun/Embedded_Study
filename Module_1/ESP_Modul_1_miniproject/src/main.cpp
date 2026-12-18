#include <Arduino.h>
#include "Button.h"

#define ADC_PIN 4
#define RELAY_PIN 9
#define LED_PIN 11
#define MODE_PIN 12
#define ONOFF_PIN 18

#define ADC_THRESHOLD_ON 1800
#define ADC_THRESHOLD_OFF 2200

unsigned long previousMillis = 0;
const unsigned long adcIntervalMs = 200;

bool relayState = false;
bool isAutoMode = true;

Button Mode(MODE_PIN);
Button OnOff(ONOFF_PIN);

void updateLeds()
{
  digitalWrite(LED_PIN, isAutoMode ? LOW : HIGH);
}

void setup()
{
  pinMode(RELAY_PIN, OUTPUT);
  pinMode(LED_PIN, OUTPUT);

  Mode.begin();
  OnOff.begin();

  digitalWrite(RELAY_PIN, LOW);
  updateLeds();

  analogReadResolution(12);
  analogSetAttenuation(ADC_11db);
}

void loop()
{

  if (Mode.isPressed()) {
    isAutoMode = !isAutoMode;
    updateLeds();
  }

  if (OnOff.isPressed() && !isAutoMode) {
    relayState = !relayState;
    digitalWrite(RELAY_PIN, relayState ? HIGH : LOW);
  }

  unsigned long currentMillis = millis();
  if (currentMillis - previousMillis >= adcIntervalMs) {
    previousMillis = currentMillis;

    if (isAutoMode) {
      int adcRawData = analogRead(ADC_PIN);

      if (!relayState && adcRawData <= ADC_THRESHOLD_ON) {
        relayState = true;
        digitalWrite(RELAY_PIN, HIGH);
      }
      else if (relayState && adcRawData >= ADC_THRESHOLD_OFF) {
        relayState = false;
        digitalWrite(RELAY_PIN, LOW);
      }
    }
  }
}