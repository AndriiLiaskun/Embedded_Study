#include <Arduino.h>

class Led {
public:
  Led(uint8_t pin, uint32_t intervalMs, bool activeLow = false)
      : pin_(pin), intervalMs_(intervalMs), activeLow_(activeLow) {}

  void init(uint32_t now) {
    pinMode(pin_, OUTPUT);
    set(false);
    lastToggle_ = now;
  }

  void update(uint32_t now) {
    // Беззнакова різниця працює і після переповнення millis().
    const uint32_t elapsed = now - lastToggle_;
    if (elapsed < intervalMs_) return;
    const uint32_t steps = elapsed / intervalMs_;
    lastToggle_ += steps * intervalMs_;
    if (steps % 2 != 0) set(!on_);
  }

private:
  void set(bool on) {
    on_ = on;
    digitalWrite(pin_, (on_ != activeLow_) ? HIGH : LOW);
  }

  const uint8_t pin_;
  const uint32_t intervalMs_;
  const bool activeLow_;
  bool on_ = false;
  uint32_t lastToggle_ = 0;
};

// GPIO, час між перемиканнями в мс (>0), інверсія.
// Повний період блимання дорівнює двом інтервалам.
Led leds[] = {
  {18, 200},        // D1
  {17, 500},        // D2
  {16, 750},        // D3
  {15, 1000, true}  // D4 через BC557B, вмикається низьким рівнем
};

void setup() {
  const uint32_t now = millis();
  for (auto &led : leds) led.init(now);
}

void loop() {
  const uint32_t now = millis();
  for (auto &led : leds) led.update(now);
}
