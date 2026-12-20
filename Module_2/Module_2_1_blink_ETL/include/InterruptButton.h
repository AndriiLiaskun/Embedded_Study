//
// Created by Veinbyte on 20-Dec-26.
//

#ifndef MODULE_2_1_BLINK_ETL_INTERRUPTBUTTON_H
#define MODULE_2_1_BLINK_ETL_INTERRUPTBUTTON_H

#include <Arduino.h>


class InterruptButton
{
public:
    explicit InterruptButton(uint8_t pin) : pin_(pin)
    {
    }

    void Init()
    {
        pinMode(pin_, INPUT_PULLUP);
        pressed_.store(digitalRead(pin_) == LOW);
        attachInterruptArg(pin_, OnChange, this, CHANGE);
    }

    bool IsPressed() const
    {
        return pressed_.load();
    }

private:
    static void ARDUINO_ISR_ATTR OnChange(void* arg)
    {
        auto* button = static_cast<InterruptButton*>(arg);
        button->pressed_.store(digitalRead(button->pin_) == LOW);
    }

    uint8_t pin_;
    std::atomic<bool> pressed_{false};
};


#endif //MODULE_2_1_BLINK_ETL_INTERRUPTBUTTON_H
