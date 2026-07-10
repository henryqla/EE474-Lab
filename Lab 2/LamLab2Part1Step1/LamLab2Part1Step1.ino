#include "driver/gpio.h"
#include "soc/io_mux_reg.h"
#include "soc/gpio_reg.h"
#include "soc/gpio_periph.h"
#define GPIO_PIN 5 // GPIO5
void setup() {
 // This predefined macro sets the functionality of a specified pin (to UART, SPI, 
 // GPIO, etc). Here we are setting pin 5 to be a general purpose input/output 
 // pin.
  PIN_FUNC_SELECT(GPIO_PIN_MUX_REG[GPIO_PIN], PIN_FUNC_GPIO);

  *((volatile uint32_t *) GPIO_ENABLE_REG) |= (1 << GPIO_PIN); // Set the pin to an output. 
}
void loop() {
  *((volatile uint32_t *) GPIO_OUT_REG) |= (1 << GPIO_PIN); // Turn on the LED by going into the output register and turning on our pin.

  // Wait for 1 second
  delay(1000);

  *((volatile uint32_t *) GPIO_OUT_REG) &= ~(1 << GPIO_PIN); // Turn off the LED by going into the output register and setting it to 0 using a bit mask.
  delay(1000); // Wait for 1 second
}
