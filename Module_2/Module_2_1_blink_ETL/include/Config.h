//
// Created by Veinbyte on 20-Dec-26.
//

#ifndef MODULE_2_1_BLINK_ETL_CONFIG_H
#define MODULE_2_1_BLINK_ETL_CONFIG_H
#include <cstdint>
#include <pins_arduino.h>


class Config
{
public:
    static constexpr uint8_t LED_PIN = LED_BUILTIN;
    static constexpr uint8_t BUTTON_PIN = 0;
    static constexpr uint32_t BLINK_PERIOD_MS = 500;
};


#endif //MODULE_2_1_BLINK_ETL_CONFIG_H
