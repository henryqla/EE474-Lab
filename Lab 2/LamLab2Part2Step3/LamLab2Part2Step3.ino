#include "driver/gpio.h"
#include "soc/io_mux_reg.h"
#include "soc/gpio_reg.h"
#include "soc/gpio_periph.h"
#include "soc/timer_group_reg.h"

// Constant for the pin we're working with
#define GPIO_PIN 5
#define LED_TOGGLE_INTERVAL 50000 // Arbitrary 1000.

// Timer masks/Constants
#define TIMER_DIVIDER_SHIFT 13
#define TIMER_PRESCALER 80
#define TIMER_DIVIDER_MASK (0xFFFF << TIMER_DIVIDER_SHIFT)
#define TIMER_INCREMENT_MODE (1 << 30) // In the time config register, increase is bit 30 so turn on bit 30.
#define TIMER_ENABLE (1 << 31) // In the time config register, enable is bit 31 so turn on bit 31.

void setup() {
  PIN_FUNC_SELECT(GPIO_PIN_MUX_REG[GPIO_PIN], PIN_FUNC_GPIO); // Go into the GPIO_PIN mux register and set our pin to GPIO 
  *((volatile uint32_t *) GPIO_ENABLE_REG) |= (1<< GPIO_PIN); // Set the pin to an output. 

  uint32_t timer_config = *((volatile uint32_t *) TIMG_T0CONFIG_REG(0)); // Define our timer, copies current timer state.
  timer_config &= ~TIMER_DIVIDER_MASK; // Clear everything that is in the divider field of our configuration
  timer_config |= (TIMER_PRESCALER << TIMER_DIVIDER_SHIFT); // Set the divider field based on our prescaler.
  timer_config |= TIMER_INCREMENT_MODE; // Turn on bit 30 in timer_config
  timer_config |= TIMER_ENABLE; // Turn on bit 31 in timer_config
  *((volatile uint32_t *) TIMG_T0CONFIG_REG(0)) = timer_config;
  *((volatile uint32_t *) TIMG_T0UPDATE_REG(0)) = 1; // Write to timer update register. 
}

void loop() {
  // Track last toggle time 
  static uint32_t last_toggle_time = 0;

  uint32_t current_time = 0; // Define current time
  *((volatile uint32_t *) TIMG_T0UPDATE_REG(0)) = 1; // Set update reg to high to we know to read current time
  current_time = *((volatile uint32_t *) TIMG_T0LO_REG(0)); // Set current time to be the current time by accessing the lower 32 bits of our counter

  if ((current_time - last_toggle_time) >= LED_TOGGLE_INTERVAL) {
    uint32_t gpio_out = 0; // define gpio_out
    gpio_out = *((volatile uint32_t *) GPIO_OUT_REG); // Set gpio_out to be equal to the register
    *((volatile uint32_t *) GPIO_OUT_REG) ^= (1 << GPIO_PIN); // Set our GPIO pin to 1 using xor
    last_toggle_time = current_time;
  }
  *((volatile uint32_t *) TIMG_T0UPDATE_REG(0)) = 1; // Update counter by writing to the update register
}