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

            const int adcValue = analogRead(Config::POT_PIN);
            const uint32_t highTime = map(adcValue, 0, 4095, 0, Config::PWM_PERIOD_US);
            _pendingPulse = {highTime, Config::PWM_PERIOD_US - highTime};
        }
    }

    // Формування програмного ШІМ-сигналу на піні
    void UpdateSoftwarePWM(uint32_t currentTime)
    {
        const uint32_t period = _activePulse.highTime + _activePulse.lowTime;
        uint32_t phase = currentTime - _periodStartTime;
        if (phase >= period)
        {
            phase %= period;
            _periodStartTime = currentTime - phase;
            // Застосовуємо нову тривалість імпульсу з початку періоду.
            _activePulse = _pendingPulse;
        }

        const bool pinState = phase < _activePulse.highTime;
        if (pinState != _pinState)
        {
            _pinState = pinState;
            digitalWrite(Config::MOTOR_PIN, pinState ? HIGH : LOW);
        }
    }
    void Init()
    {
        pinMode(Config::MOTOR_PIN, OUTPUT);
        digitalWrite(Config::MOTOR_PIN, LOW);
        _periodStartTime = micros();
    }
    void Update(uint32_t currentTime)
    {
        UpdateSoftwarePWM(currentTime);
        UpdatePotentiometer(currentTime);
    }
    private:
    struct PulseTiming
    {
        uint32_t highTime;
        uint32_t lowTime;
    };

    uint32_t _periodStartTime = 0;
    uint32_t _lastAdcTime = 0; // Час останнього зчитування потенціометра

    PulseTiming _activePulse{0, Config::PWM_PERIOD_US};
    PulseTiming _pendingPulse = _activePulse;
    bool _pinState = LOW;
};

#endif //M_2_2_ESP_ARD_SOFTPWM_MOTOR_MOTORENGINE_H
