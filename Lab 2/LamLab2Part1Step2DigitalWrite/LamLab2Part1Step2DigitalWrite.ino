#include "driver/gpio.h"
#include "soc/io_mux_reg.h"
#include "soc/gpio_reg.h"
#include "soc/gpio_periph.h"
#define GPIO_PIN 5 // GPIO5
void setup() {
 // Set a pin as output
  pinMode(GPIO_PIN, OUTPUT);
}
void loop() {
  for (int i = 0; i < 1000; i++){
    digitalWrite(GPIO_PIN, HIGH);
    digitalWrite(GPIO_PIN, LOW);
  }
  unsigned long dwTime = micros();
  printf("Digital Write Time = %lu", dwTime);
}
