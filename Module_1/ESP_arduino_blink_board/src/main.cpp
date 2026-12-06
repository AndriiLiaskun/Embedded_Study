#include <Arduino.h>

#define GREEN_LED_OUT 15 
#define BLUE_LED_OUT 17
#define RED_LED_OUT 8

void setup() {
  Serial.begin(115200);

  pinMode(GREEN_LED_OUT, OUTPUT);
  pinMode(BLUE_LED_OUT, OUTPUT);
  pinMode(RED_LED_OUT, OUTPUT);
}

void loop() {
  digitalWrite(GREEN_LED_OUT, LOW);
  Serial.println("Green LED ON");
  delay(1000);
  digitalWrite(GREEN_LED_OUT, HIGH);
  Serial.println("Green LED OFF");
  delay(1000);

  digitalWrite(BLUE_LED_OUT, LOW);
  Serial.println("Blue LED ON");
  delay(1000);
  digitalWrite(BLUE_LED_OUT, HIGH);
  Serial.println("Blue LED OFF");
  delay(1000);

  digitalWrite(RED_LED_OUT, LOW);
  Serial.println("Red LED ON");
  delay(1000);
  digitalWrite(RED_LED_OUT, HIGH);
  Serial.println("Red LED OFF");
  delay(1000);
}

