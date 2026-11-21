#include <Stepper.h>
#include <IRremote.hpp>

enum State {
  IDLE,
  SHUFFLING,
  DEALING
};

State CurrentState = IDLE;

const int dcl_forward_pin = 13;
const int dcl_backward_pin = 12;
const int dcl_enable_pin = 11;

const int dcr_enable_pin = 10;
const int dcr_backward_pin = 9;
const int dcr_forward_pin = 8;

const int dc_speed = 255;

const int shuffle_seconds = 10;

const int steps_per_revolution = 2048;
const int rpm = 15;

Stepper rackAndPinionRotation (steps_per_revolution, A3, A1, A2, A0);

void setup() {
  IrReceiver.begin(3);

  rackAndPinionRotation.setSpeed(rpm);

  pinMode(dcl_forward_pin, OUTPUT);
  pinMode(dcl_backward_pin, OUTPUT);

  pinMode(dcr_forward_pin, OUTPUT);
  pinMode(dcr_backward_pin, OUTPUT);
}

void shuffleCards() {
  analogWrite(dcl_enable_pin, dc_speed);
  analogWrite(dcr_enable_pin, dc_speed);

  digitalWrite(dcl_backward_pin, HIGH);
  digitalWrite(dcr_forward_pin, HIGH);

  delay(1000 * shuffle_seconds);

  digitalWrite(dcl_backward_pin, LOW);
  digitalWrite(dcr_forward_pin, LOW);
}

void dealCards() {
  rackAndPinionRotation.step(steps_per_revolution);
  delay(5000);
  rackAndPinionRotation.step(-steps_per_revolution);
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
      shuffleCards();
      CurrentState = DEALING;
      break;
    case DEALING:
      dealCards();
      CurrentState = IDLE;
      break;
  }
}
