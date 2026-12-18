#include <Arduino.h>

// Stepper Motors
#define MicrosFreq 20000

#define Stepper1 4
#define Stepper1Min 500
#define Stepper1Max 2500
uint16_t stepper1Angle = 0;
long lastMoveStart1 = 0;
bool stepper1Moving = false;

#define Stepper2 16
#define Stepper2Min 500
#define Stepper2Max 800
uint16_t stepper2Angle = 0;
long lastMoveStart2 = 0;
bool stepper2Moving = false;




// Switch
#define Switch 17
#define switchWaitTime 200

long lastSwitchTime = 0;

// Animations
bool inAnimation = false;

uint16_t animWaitTime;
long lastAnimWait = 0;
uint8_t animIndex = 0;


double catPeakAnglesStepper1[] = {0, 0.1, 0}; //tbd
double catPeakAnglesStepper2[] = {0.5, 1, 0}; //tbd
double catPeakPauses[] = {0, 1500, 5000}; //tbd


void stepperMove(uint8_t stepper, uint16_t microsecs, long *lastMoveStart, bool *stepperMoving) {
  long currentTime = micros();
  if (!(*stepperMoving)) {
    if (currentTime - (*lastMoveStart) >= MicrosFreq) {
      digitalWrite(stepper, HIGH);
      (*lastMoveStart) = currentTime;
      (*stepperMoving) = true;
    }
  } else {
    if (currentTime - (*lastMoveStart) >= microsecs) {
      digitalWrite(stepper, LOW);
      (*stepperMoving) = false;
    }
  }

}



void setup() {
  Serial.begin(9600);
  Serial.println("Stepper Motor Control");
  pinMode(Stepper1, OUTPUT);
  pinMode(Stepper2, OUTPUT);
  pinMode(Switch, INPUT_PULLUP);
}

void loop() {
  
  if (inAnimation) {    
    if (millis() - lastAnimWait >= catPeakPauses[animIndex]) {
      lastAnimWait = millis();
      stepper1Angle = catPeakAnglesStepper1[animIndex] * (Stepper1Max - Stepper1Min) + Stepper1Min;
      stepper2Angle = catPeakAnglesStepper2[animIndex] * (Stepper2Max - Stepper2Min) + Stepper2Min;
      Serial.print("Animation step: ");
      Serial.println(animIndex);
      Serial.print("Stepper1 angle: ");
      Serial.println(stepper1Angle);
      Serial.print("Stepper2 angle: ");
      Serial.println(stepper2Angle);
      animIndex++;      
      if (animIndex > sizeof(catPeakAnglesStepper1) / sizeof(catPeakAnglesStepper1[0])) {        
        inAnimation = false;
        Serial.println("Animation finished");
      }      
    }        
  }
  else {
    if (millis() - lastSwitchTime >= switchWaitTime) {
      lastSwitchTime = millis();
      if (digitalRead(Switch) == LOW) {
        inAnimation = true;
        animIndex = 0;
        Serial.println("Switch pressed, starting animation");
      }
    }
  }  
  stepperMove(Stepper1, stepper1Angle, &lastMoveStart1, &stepper1Moving);
  stepperMove(Stepper2, stepper2Angle, &lastMoveStart2, &stepper2Moving);
}




