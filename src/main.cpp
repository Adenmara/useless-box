#include <Arduino.h>

#define Stepper1 2

#define MicrosDegree0 500
#define MicrosDegree45 1000
#define MicrosDegree90 1500
#define MicrosDegree135 2000
#define MicrosDegree180 2500

#define MicrosFreq 20000

long lastMoveStart = 0;
bool stepperMoving = false;

long lastMoveChange = 0;
uint16_t MoveDelay = 1000;
uint8_t moveType = 0;

void stepperMove(uint8_t stepper, uint16_t microsecs, uint8_t type) {
  long currentTime = micros();
  if (!stepperMoving) {
    if (currentTime - lastMoveStart >= MicrosFreq) {
      digitalWrite(stepper, HIGH);
      lastMoveStart = currentTime;
      stepperMoving = true;
    }
  } else {
    if (currentTime - lastMoveStart >= microsecs) {
      digitalWrite(stepper, LOW);
      stepperMoving = false;
    }
  }

}

void setup() {
  Serial.begin(9600);
  Serial.println("Stepper Motor Control");
  pinMode(Stepper1, OUTPUT);
}

void loop() {
  
  if (millis() - lastMoveChange >= MoveDelay) {
    lastMoveChange = millis();
    moveType++;
    if (moveType > 1) {
      moveType = 0;
    }
    Serial.print("Move Type: ");
    Serial.println(moveType);
  }
  switch (moveType) {
    case 0:
      stepperMove(Stepper1, MicrosDegree0, moveType);
      break;
    case 1:
      stepperMove(Stepper1, MicrosDegree45, moveType);
      break;
    case 2:
      stepperMove(Stepper1, MicrosDegree90, moveType);
      break;
  }

}
