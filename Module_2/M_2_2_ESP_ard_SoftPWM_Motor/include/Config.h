//
// Created by Veinbyte on 23-Dec-26.
//

#ifndef M_2_2_ESP_ARD_SOFTPWM_MOTOR_CONFIG_H
#define M_2_2_ESP_ARD_SOFTPWM_MOTOR_CONFIG_H

namespace Config
{
    constexpr uint8_t POT_PIN = 4;               // GPIO 4 - ADC1
    constexpr uint8_t MOTOR_PIN = 15;            // GPIO 15 - PWM
    constexpr uint32_t PWM_PERIOD_US = 2000;     // 500 Гц (период 2000 мкс)
    constexpr uint32_t ADC_INTERVAL_US = 100000; // Інтервал опитування АЦП (100 мс)
}


#endif //M_2_2_ESP_ARD_SOFTPWM_MOTOR_CONFIG_H