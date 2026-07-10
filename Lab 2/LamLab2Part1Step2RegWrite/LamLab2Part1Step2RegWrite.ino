#include "driver/gpio.h"
#include "soc/io_mux_reg.h"
#include "soc/gpio_reg.h"
#include "soc/gpio_periph.h"
#define GPIO_PIN 5 // GPIO5
void setup() {
 // Set a pin as output
  PIN_FUNC_SELECT(GPIO_PIN_MUX_REG[GPIO_PIN], PIN_FUNC_GPIO);

  *((volatile uint32_t *) GPIO_ENABLE_REG) |= (1 << GPIO_PIN); // Set the pin to an output. 
}
void loop() {
  for (int i = 0; i < 1000; i++){
    *((volatile uint32_t *) GPIO_OUT_REG) |= (1 << GPIO_PIN); // Turn on the LED by going into the output register and turning on our pin.
    *((volatile uint32_t *) GPIO_OUT_REG) &= ~(1 << GPIO_PIN);
  }
  unsigned long regTime = micros();
  printf("Register Write Time = %lu", regTime);
}
