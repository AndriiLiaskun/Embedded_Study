//
// Created by Veinbyte on 23-Dec-26.
//

#ifndef M_2_2_ESP_ARD_SOFTPWM_MOTOR_MOTORENGINE_H
#define M_2_2_ESP_ARD_SOFTPWM_MOTOR_MOTORENGINE_H

#include <Arduino.h>
#include "Config.h"


class MotorEngine
{
    public:
    // Опитування потенціометра та розрахунок тривалості імпульсів
    void UpdatePotentiometer(uint32_t currentTime)
    {
        if (currentTime - _lastAdcTime >= Config::ADC_INTERVAL_US)
        {
            _lastAdcTime = currentTime;

            int adcValue = analogRead(Config::POT_PIN);
            _highTime = map(adcValue, 0, 4095, 0, Config::PWM_PERIOD_US);
            _lowTime = Config::PWM_PERIOD_US - _highTime;
        }
    }

    // Формування програмного ШІМ-сигналу на піні
    void UpdateSoftwarePWM(uint32_t currentTime)
    {
        if (_highTime == 0)
        {
            if (_pinState != LOW)
            {
                _pinState = LOW;
                digitalWrite(Config::MOTOR_PIN, LOW);
            }
            return;
        }

        if (_highTime >= Config::PWM_PERIOD_US)
        {
            if (_pinState != HIGH)
            {
                _pinState = HIGH;
                digitalWrite(Config::MOTOR_PIN, HIGH);
            }
            return;
        }

        if (_pinState == HIGH && (currentTime - _lastSwitchTime >= _highTime))
        {
            _pinState = LOW;
            digitalWrite(Config::MOTOR_PIN, LOW);
            _lastSwitchTime = currentTime;
        }
        else if (_pinState == LOW && (currentTime - _lastSwitchTime >= _lowTime))
        {
            _pinState = HIGH;
            digitalWrite(Config::MOTOR_PIN, HIGH);
            _lastSwitchTime = currentTime;
        }
    }
    void Init()
    {
        pinMode(Config::MOTOR_PIN, OUTPUT);
        digitalWrite(Config::MOTOR_PIN, LOW);
    }
    private:
    uint32_t _lastSwitchTime = 0;
    uint32_t _lastAdcTime = 0; // Час останнього зчитування потенціометра

    uint32_t _highTime = 0;                    // Час високого рівня (мкс)
    uint32_t _lowTime = Config::PWM_PERIOD_US; // Час низького рівня (мкс)
    bool _pinState = LOW;
};

#endif //M_2_2_ESP_ARD_SOFTPWM_MOTOR_MOTORENGINE_H