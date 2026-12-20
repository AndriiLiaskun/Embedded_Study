#include <Arduino.h>
#include <etl/vector.h>
#include <Config.h>
#include <Led.h>
#include <InterruptButton.h>

etl::vector<Led, 2> leds;
etl::vector<InterruptButton, 2> buttons;

void setup()
{
    Serial.begin(115200);
    leds.emplace_back(Config::LED_PIN);
    leds[0].Init();
    buttons.emplace_back(Config::BUTTON_PIN);
    buttons[0].Init();
}

void loop()
{
    while (!buttons[0].IsPressed())
    {
    }
    constexpr uint32_t iterationsPerReport = 1000;
    static uint32_t counter = 0;
    static uint32_t duration = 0;

    const uint32_t start = micros();
    leds[0].Blink();
    duration += micros() - start;

    counter++;
    if (counter == iterationsPerReport)
    {
        Serial.printf("Duration of %lu Blink() calls: %lu us\n",
                      static_cast<unsigned long>(iterationsPerReport),
                      static_cast<unsigned long>(duration));
        counter = 0;
        duration = 0;
    }
}
