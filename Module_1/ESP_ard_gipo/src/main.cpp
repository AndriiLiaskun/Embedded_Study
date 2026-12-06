#include <Arduino.h>
#include <Adafruit_NeoPixel.h>
#include <Ticker.h>

// #define BUTTON_PIN 15  // макрос
#define BUTTON_PIN 0  // макрос
#define RGB_LED_48 48 // макрос
#define GPIO_15 15    // макрос
#define GPIO_16 16    // макрос

Adafruit_NeoPixel led(1, RGB_LED_48, NEO_GRB + NEO_KHZ800);
uint8_t colorIndex = 0;      // Індекс кольору (0 - зелений, 1 - червоний, 2 - синій)
bool lastButtonState = HIGH; // Змінна для збереження попереднього стану кнопки

Ticker blinkTimer;

void setup()
{
  // Ініціалізація послідовного інтерфейсу для відладки
  Serial.begin(115200);
  delay(1000); // Очікування стабілізації Serial

  pinMode(BUTTON_PIN, INPUT_PULLUP);   // Вхід з внутрішнім pull-up резистором
  pinMode(GPIO_15, OUTPUT_OPEN_DRAIN); // Встановлення GPIO 15 як вихід
  pinMode(GPIO_16, INPUT_PULLUP);      // Вхід з внутрішнім pull-up резистором
  digitalWrite(GPIO_15, HIGH);

  // Ініціалізація RGB світлодіода
  led.begin();
  led.setBrightness(30);
  led.clear();
  led.show();
}

void BootButtonPressed()
{

  bool buttonState = digitalRead(BUTTON_PIN);

  // Логіка керування
  if (lastButtonState == HIGH && buttonState == LOW)
  {
    switch (colorIndex)
    {
    case 0:
      // Зміна кольору на зелений
      led.setPixelColor(0, led.Color(0, 255, 0));
      Serial.println("GREEN");
      break;

    case 1:
      // Зміна кольору на червоний
      led.setPixelColor(0, led.Color(255, 0, 0));
      Serial.println("RED");
      break;

    case 2:
      // Зміна кольору на синій
      led.setPixelColor(0, led.Color(0, 0, 255));
      Serial.println("BLUE");
      break;
    }

    led.show();

    colorIndex = (colorIndex + 1) % 3;

    // Антидребезг
    delay(50);
  }

  lastButtonState = buttonState;
}

void toggleLamp()
{
  static bool lampOn = false;
  lampOn = !lampOn;
  digitalWrite(GPIO_15, lampOn ? LOW : HIGH);
}

void CommonButtonPressed()
{
  static bool lastCommonButtonState = HIGH;
  bool buttonState = digitalRead(GPIO_16);

  int bigInterval = 1000;
  int shortInterval = 100;
  static int interval = shortInterval;

  if (buttonState == lastCommonButtonState)
    return;

  delay(20);

  buttonState = digitalRead(GPIO_16);

  if (lastCommonButtonState == HIGH && buttonState == LOW)
  {
    interval = (interval == shortInterval) ? bigInterval : shortInterval;
    blinkTimer.detach();
    blinkTimer.attach_ms(interval, toggleLamp);
  }
  lastCommonButtonState = buttonState;
}

void loop()
{
  BootButtonPressed();
  CommonButtonPressed();
}