
#include <Stepper.h>
#include <IRremote.hpp>

enum State {
  IDLE,
  SHUFFLING,
  DEALING
};

State CurrentState = IDLE;

// Motor 1 pins
#define E1 6
#define I1 5
#define I2 7

// Motor 2 pins
#define E2 10
#define IT1 9
#define IT2 8

const int dc_speed = 255;
const int shuffle_seconds = 30;

// Stepper motor
const int steps_per_revolution = 2048;
const int rpm = 15;

Stepper flagRotation(
  steps_per_revolution, A2, A4, A3, A5
);

void setup() {
  
  Serial.begin(9600);

  // IR receiver
  IrReceiver.begin(13);

  // Motor 1
  pinMode(E1, OUTPUT);
  pinMode(I1, OUTPUT);
  pinMode(I2, OUTPUT);

  // Motor 2
  pinMode(E2, OUTPUT);
  pinMode(IT1, OUTPUT);
  pinMode(IT2, OUTPUT);

  // Stepper
  flagRotation.setSpeed(rpm);
}

void shuffleCards() {

  // Motor 1 ON
  analogWrite(E1, dc_speed);
  digitalWrite(I1, HIGH);
  digitalWrite(I2, LOW);

  // Motor 2 ON
  // delay(1000);
  analogWrite(E2, dc_speed);
  digitalWrite(IT1, HIGH);
  digitalWrite(IT2, LOW);

  // Run both motors simultaneously
  delay(1000 * shuffle_seconds);

  // Motor 1 OFF
  analogWrite(E1, 0);

  // Motor 2 OFF
  analogWrite(E2, 0);
}

void dealCards() {
  flagRotation.step(-steps_per_revolution / 4);

  delay(5000);

  flagRotation.step(steps_per_revolution / 4);
}

void loop() {

  switch(CurrentState) {

    case IDLE:
      Serial.println("Idle");

      if(IrReceiver.decode()) {

        uint16_t address = IrReceiver.decodedIRData.address;
        uint16_t command = IrReceiver.decodedIRData.command;

        if(address == 0x0 && command == 0x45) {
          Serial.println("Now moving to shuffling!");

          delay(2000);
          CurrentState = SHUFFLING;
        }

        IrReceiver.resume();
      }
      break;

    case SHUFFLING:
      Serial.println("Shuffling cards...");

      shuffleCards();

      CurrentState = DEALING;
      break;

    case DEALING:
      Serial.println("Dealing cards...");

      dealCards();

      CurrentState = IDLE;
      break;
  }
}
