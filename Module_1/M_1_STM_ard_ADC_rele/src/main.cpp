#include <Arduino.h>

// Native USB: PA11 - D"-"; PA12 - D"+";

#define analogPin PB0 // (PA0..PA7, PB0, PB1)
#define VREF 3.3
#define ADC_RESOLUTION 4095.0
#define THRESHOLD_ON_MV 1100
#define THRESHOLD_OFF_MV 1500
#define LED_PIN PA0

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
  Serial.begin(115200);
  analogReadResolution(12); // АЦП 12 бит (0..4095)
  pinMode(LED_PIN, OUTPUT);
}

void loop()
{
  unsigned long currentMillis = millis();
  if (currentMillis - previousMillis >= adcIntervalMs)
  {
    previousMillis = currentMillis;
    int rawValue = analogRead(analogPin);
    //  rawValue -> V
    float voltage = rawValue * (VREF / ADC_RESOLUTION);

    Serial.print("ADC: ");
    Serial.print(rawValue);
    Serial.print(" | Voltage: ");
    Serial.print(voltage, 3);
    Serial.println(" V");

    if (!ledState && rawValue <= THRESHOLD_ON_MV)
    {
      digitalWrite(LED_PIN, HIGH); // Turn on the LED
      ledState = true;
    }
    else if (ledState && rawValue >= THRESHOLD_OFF_MV)
    {
      digitalWrite(LED_PIN, LOW); // Turn off the LED
      ledState = false;
    }
  }
}
