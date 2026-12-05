#include <Stepper.h>
#include <IRremote.hpp>

enum State {
  IDLE,
  SHUFFLING,
  DEALING
};

State CurrentState = SHUFFLING;

const int dcl_input_1 = 7;
const int dcl_input_2 = 5;
const int dcl_enable_pin = 6;

const int dcr_enable_pin = 10;
const int dcr_input_1 = 9;
const int dcr_input_2 = 8;

const int dc_speed = 255;

const int shuffle_seconds = 10;
const int shuffle_side_delay = 1;

const int steps_per_revolution = 2048;
const int rpm = 15;

Stepper rackAndPinionRotation (steps_per_revolution, A2, A4, A3, A5);

void setup() {
  IrReceiver.begin(13);

  rackAndPinionRotation.setSpeed(rpm);

  pinMode(dcl_input_1, OUTPUT);
  pinMode(dcl_input_2, OUTPUT);

  pinMode(dcr_input_1, OUTPUT);
  pinMode(dcr_input_2, OUTPUT);
}

void shuffleCards() {
  analogWrite(dcl_enable_pin, dc_speed);
  analogWrite(dcr_enable_pin, dc_speed);

  digitalWrite(dcl_input_2, HIGH);

  delay(1000 * shuffle_side_delay);
  digitalWrite(dcr_input_2, HIGH);

  delay(1000 * shuffle_seconds);

  digitalWrite(dcl_input_2, LOW);
  digitalWrite(dcr_input_2, LOW);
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
