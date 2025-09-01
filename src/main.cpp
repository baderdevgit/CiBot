#include <Arduino.h>
#include <ESP32Servo.h>

// Pins (change these based on your wiring)
#define SERVO1_PIN  13
#define SERVO2_PIN  14
#define IR_PIN      27   // IR sensor digital output pin
#define RELAY_PIN   26

Servo servo1;
Servo servo2;

bool irTriggered = false;
bool relayLatched = false; // prevents relay from turning on again

const int servo_1_starting_pos = 165;
const int servo_1_ending_pos = 45;
const int servo_2_starting_pos = 0;
const int servo_2_ending_pos = 120;
const int IR_DETECTED = 0;
const int IR_UNDETECTED = 1;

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
  servo1.write(servo_1_starting_pos);
  servo2.write(servo_2_starting_pos);

  // Relay pin setup
  pinMode(RELAY_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, LOW);

  // IR sensor input
  pinMode(IR_PIN, INPUT);
}

void loop() {
  int irState = digitalRead(IR_PIN);

  //IR TRIGGERED FOR THE FIRST TIME
  if (irState == IR_DETECTED && !irTriggered && !relayLatched) {

    irTriggered = true;

    servo1.write(servo_1_ending_pos);
    servo2.write(servo_2_ending_pos);

    delay(500); //wait a moment for the servos to hit their mark

    digitalWrite(RELAY_PIN, HIGH); // turn relay on
  }

  if (irState == IR_UNDETECTED && irTriggered) {
    relayLatched = true;

    digitalWrite(RELAY_PIN, LOW); // turn relay off
    servo1.write(servo_1_starting_pos);
    servo2.write(servo_2_starting_pos); 
  }
}

