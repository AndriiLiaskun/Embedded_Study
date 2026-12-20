//
// Created by Veinbyte on 20-Dec-26.
//

#ifndef MODULE_2_1_BLINK_ETL_LED_H
#define MODULE_2_1_BLINK_ETL_LED_H

#include <Arduino.h>
#include <Config.h>

#include "LedState.h"


class Led
{
public:
    explicit Led(uint8_t pin) : pin_(pin)
    {
    }

    LedState GetState() const
    {
        return ledState_;
    }

    void SetState(LedState newState)
    {
        ledState_ = newState;

        digitalWrite(pin_, ledState_ == LedState::On ? HIGH : LOW);
    }

    void Init()
    {
        pinMode(pin_,OUTPUT);
        SetState(LedState::Off);
    }

    void Blink()
    {
        static uint32_t lastBlinkMillis = 0;
        uint32_t currentMillis = millis();
        if ((currentMillis - lastBlinkMillis) >= Config::BLINK_PERIOD_MS)
        {
            lastBlinkMillis = currentMillis;
            SetState(ledState_ == LedState::Off ? LedState::On : LedState::Off);
        }
    }

private:
    uint8_t pin_;
    LedState ledState_{LedState::Off};
};


#endif //MODULE_2_1_BLINK_ETL_LED_H
