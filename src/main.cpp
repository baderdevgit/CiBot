#include <Arduino.h>
#include <ESP32Servo.h>

// Pins (change these based on your wiring)
#define SERVO1_PIN  18
#define SERVO2_PIN  19
#define IR_PIN      34   // IR sensor digital output pin
#define RELAY_PIN   23

Servo servo1;
Servo servo2;

bool irTriggered = false;
bool relayLatched = false; // prevents relay from turning on again

void setup() {
  Serial.begin(115200);

  // Allow allocation of all timers
  ESP32PWM::allocateTimer(0);
  ESP32PWM::allocateTimer(1);
  ESP32PWM::allocateTimer(2);
  ESP32PWM::allocateTimer(3);

  // Attach servos with a standard range
  servo1.setPeriodHertz(50);    // standard 50Hz servo
  servo2.setPeriodHertz(50);
  servo1.attach(SERVO1_PIN, 500, 2400); // typical pulse range
  servo2.attach(SERVO2_PIN, 500, 2400);

  // Set initial servo positions
  servo1.write(0);
  servo2.write(180);

  // Relay pin setup
  pinMode(RELAY_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, LOW);

  // IR sensor input
  pinMode(IR_PIN, INPUT);
}

void loop() {
  int irState = digitalRead(IR_PIN);

  if (irState == HIGH && !irTriggered && !relayLatched) {
    // IR triggered (first time)
    irTriggered = true;

    Serial.println("IR Triggered!");
    servo1.write(90);
    servo2.write(90);

    delay(500); // give time for servos to move
    digitalWrite(RELAY_PIN, HIGH); // turn relay on
    relayLatched = true;           // latch it so it can't be re-enabled
  }

  if (irState == LOW && irTriggered) {
    // IR untriggered
    irTriggered = false;

    Serial.println("IR Untriggered!");
    digitalWrite(RELAY_PIN, LOW); // turn relay off
    servo2.write(180); // return servo2 back
  }
}
