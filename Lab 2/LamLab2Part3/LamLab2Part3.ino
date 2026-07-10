#define LED_PIN 5
#define PR_PIN 34
#define PWM_FREQ 5000
#define PWM_RES  12      
#define PWM_MAX  ((1 << PWM_RES) - 1)

void setup() {
  ledcAttach(LED_PIN, PWM_FREQ, PWM_RES);
}

void loop() {
  // Duty is what controls the brightness of the LED so invert the 
  uint32_t duty = PWM_MAX - analogRead(PR_PIN);
  ledcWrite(LED_PIN, duty);
}
