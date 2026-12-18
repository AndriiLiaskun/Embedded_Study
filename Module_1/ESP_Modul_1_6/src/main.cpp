#include <Arduino.h>

#define ADC_PIN 4
#define VREF 3100
#define ADC_RESOLUTION 4095
#define LED_PIN 9
#define THRESHOLD_ON_MV 500
#define THRESHOLD_OFF_MV 800

unsigned long previousMillis = 0;
unsigned long adcIntervalMs = 0; // 100ms interval for ADC reading
bool ledState = false;

int RawToMillivolts(int adcRawData)
{
  return ((long)adcRawData * VREF) / ADC_RESOLUTION;
}

float calcRelativeErrorPercent(int calcVoltageMv, int calibVoltageMv)
{
  if (calibVoltageMv == 0)
  {
    return 0.0;
  }
  return ((float)abs(calcVoltageMv - calibVoltageMv) * 100.0) / calibVoltageMv;
}

void setup()
{
  // Start the Serial Monitor
  Serial.begin(115200);
  delay(1000);

  // Set the ADC resolution to 12 bits (0-4095)
  analogReadResolution(12);

  analogSetAttenuation(ADC_11db);
  pinMode(LED_PIN, OUTPUT);
}

void loop()
{
  unsigned long currentMillis = millis();
  if (currentMillis - previousMillis >= adcIntervalMs)
  {
    previousMillis = currentMillis;

    // Read the ADC RAW value
    int adcRawData = analogRead(ADC_PIN);
    // Convert the RAW value to millivolts
    int calcVoltageMv = RawToMillivolts(adcRawData);
    // Read the millivolts
    int calibVoltageMv = analogReadMilliVolts(ADC_PIN);

    float relErrorPercent = calcRelativeErrorPercent(calcVoltageMv, calibVoltageMv);

    Serial.printf("ADC value %d, Millivolts %d , Millivolts %d, Relative Error %.1f%%\n", adcRawData, calcVoltageMv, calibVoltageMv, relErrorPercent);

    if (!ledState && calibVoltageMv <= THRESHOLD_ON_MV)
    {
      digitalWrite(LED_PIN, HIGH); // Turn on the LED
      ledState = true;
    }
    else if (ledState && calibVoltageMv >= THRESHOLD_OFF_MV)
    {
      digitalWrite(LED_PIN, LOW); // Turn off the LED
      ledState = false;
    }

    // delay(200); // Wait for 200ms
  }
}