#include <Arduino.h>

// Stepper Motors
#define MicrosFreq 20000

#define StepperHead 4
#define StepperHeadEnablePin 5
#define StepperHeadMin 500
#define StepperHeadMax 800
uint16_t stepperHeadAngle = 0;
long lastMoveStartStepperHead = 0;
bool stepperHeadMoving = false;

#define StepperPaw 16
#define StepperPawMin 500
#define StepperPawMax 2300
uint16_t stepperPawAngle = 0;
long lastMoveStartStepperPaw = 0;
bool stepperPawMoving = false;

// Switch
#define Switch 2
#define switchWaitTime 200
long lastSwitchTime = 0;

// Animation
bool inAnimation = false;
uint16_t animWaitTime;
long lastAnimWait = 0;
uint8_t animIndex = 0;
uint8_t animRng = 0;

// Stepper Head Moves: 0.6 = Peaking; 0.9 = needed for Paw Out; 1.0 = Fully Open
double animationStepperHead[][40] = {
  {0.0, 0.6, 0.0, 0.0, -1}, // 00. Peak: 4 Steps
  {0.0, 0.6, 1.0, 1.0, 1.0, 0.0, 0.0, -1}, // 01. Neutral Close: 7 Steps
  {0.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 0.0, 0.0, -1}, // 02. Angry Off x3: 10 Steps
  {0.0, 0.9, 0.9, 0.9, 0.6, 1.0, 1.0, 1.0, 0.0, 0.0, -1}, // 03. Faint: 10 Steps
  {0.0, 0.6, 0.9, 1.0, 0.9, 1.0, 0.0, 0.0, -1}, // 04. Curious: 8 Steps
  {0.0, 1.0, 1.0, 1.0, 1.0, 1.0, 0.0, 0.0, -1}, // 05. Annoyed: 8 Steps
  {0.0, 0.6, 0.9, 0.6, 0.9, 0.6, 0.9, 1.0, 1.0, 0.0, 0.0, -1}, // 06. Hesitant: 12 Steps
  {0.0, 0.6, 1.0, 1.0, 0.6, 1.0, 1.0, 1.0, 0.9, 1.0, 0.0, 0.0, -1}, // 07. Panic: 12 Steps
  {0.0, 0.6, 1.0, 1.0, 0.9, 0.6, 1.0, 0.0, 0.0, 0.0, -1}, // 08. Fake Out: 10 Steps
  {0.0, 0.6, 0.9, 1.0, 1.0, 1.0, 1.0, 0.6, 0.0, 0.0, -1}, // 09. Dramatic: 10 Steps
  {0.0, 0.6, 1.0, 0.9, 1.0, 0.6, 0.0, 0.0, 0.0, -1}, // 10. Exhausted: 9 Steps
  {0.0, 0.6, 0.9, 1.0, 1.0, 1.0, 0.9, 1.0, 1.0, 0.9, 0.0, 0.0, -1}, // 11. Rebel: 12 Steps
  {0.0, 0.6, 0.0, 0.6, 0.0, 0.6, 0.9, 0.9, 1.0, 1.0, 1.0, 1.0, 0.0, 0.0, -1}, // 12. Peekaboo: 14 Steps
  {0.0, 0.6, 0.9, 0.6, 0.9, 0.6, 0.0, 0.0, 0.0, -1}, // 13. Nope: 9 Steps
  {0.0, 0.6, 1.0, 0.9, 1.0, 0.9, 1.0, 0.9, 1.0, 0.9, 1.0, 1.0, 0.9, 0.0, 0.0, -1}, // 14. Machine Gun: 15 Steps
  {0.0, 0.6, 0.9, 0.6, 0.9, 0.9, 1.0, 1.0, 0.9, 0.9, 0.0, 0.0, -1}// 15. Sleepy: 12 Steps
};


// Stepper Paw Moves: 0.7 = lay on On switch; 0.8 = lay on Off switch; 1.0 = Enough Power to turn Switch off
double animationStepperPaw[][40] = {
  {0.0, 0.0, 0.0, 0.0, -1}, // 00. Peak: 4 Steps
  {0.0, 0.0, 0.5, 1.0, 0.0, 0.0, 0.0, -1}, // 01. Neutral Close: 7 Steps
  {0.0, 0.0, 1.0, 0.5, 1.0, 0.5, 0.8, 0.5, 0.0, 0.0, -1}, // 02. Angry Off x3: 10 Steps
  {0.0, 0.0, 0.7, 0.0, 0.0, 0.0, 1.0, 0.0, 0.0, 0.0, -1}, // 03. Faint: 10 Steps
  {0.0, 0.0, 0.0, 0.5, 1.0, 0.0, 0.0, 0.0, -1}, // 04. Curious: 8 Steps
  {0.0, 0.0, 0.8, 0.5, 1.0, 0.0, 0.0, 0.0, -1}, // 05. Annoyed: 8 Steps
  {0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.5, 1.0, 0.0, 0.0, 0.0, -1}, // 06. Hesitant: 12 Steps
  {0.0, 0.0, 0.5, 0.8, 0.5, 0.8, 0.5, 1.0, 0.6, 0.0, 0.0, 0.0, -1}, // 07. Panic: 12 Steps
  {0.0, 0.0, 0.5, 0.7, 0.5, 0.0, 0.0, 0.0, 0.0, 0.0, -1}, // 08. Fake Out: 10 Steps
  {0.0, 0.0, 0.0, 0.5, 0.7, 1.0, 0.0, 0.0, 0.0, 0.0, -1}, // 09. Dramatic: 10 Steps
  {0.0, 0.0, 0.0, 0.5, 0.0, 0.0, 0.0, 0.0, 0.0, -1}, // 10. Exhausted: 9 Steps  
  {0.0, 0.0, 0.0, 0.5, 0.7, 1.0, 0.5, 0.8, 0.9, 0.0, 0.0, 0.0, -1}, // 11. Rebel: 12 Steps
  {0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.5, 0.7, 1.0, 0.0, 0.0, 0.0, -1}, // 12. Peekaboo: 14 Steps
  {0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, -1}, // 13. Nope: 9 Steps
  {0.0, 0.0, 0.5, 1.0, 0.5, 1.0, 0.5, 1.0, 0.5, 0.8, 0.5, 1.0, 0.0, 0.0, 0.0, -1}, // 14. Machine Gun: 15 Steps
  {0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.5, 0.7, 1.0, 0.0, 0.0, 0.0, -1} // 15. Sleepy: 12 Steps
};


// Animation Pauses in ms (Pauses happen before each animation)
double animationPause[][40] = {
  {0, 1500, 3000, 1000}, // 00. Peak: 4 Steps
  {0, 1000, 1500, 500, 500, 1000, 1000}, // 01. Neutral Close: 7 Steps
  {0, 500, 500, 500, 150, 150, 150, 750, 500, 1000}, // 02. Angry Off x3: 10 Steps
  {0, 1500, 1000, 2000, 1000, 2000, 500, 500, 500, 1000}, // 03. Faint: 10 Steps
  {0, 1000, 500, 1000, 1500, 500, 500, 1000}, // 04. Curious: 8 Steps
  {0, 300, 200, 150, 100, 300, 500, 1000}, // 05. Annoyed: 8 Steps
  {0, 1000, 500, 1000, 300, 1000, 300, 500, 200, 500, 1000, 1000}, // 06. Hesitant: 12 Steps
  {0, 250, 200, 150, 150, 150, 150, 200, 250, 150, 500, 1000}, // 07. Panic: 12 Steps
  {0, 1000, 500, 500, 1000, 500, 300, 500, 500, 1000}, // 08. Fake Out: 10 Steps
  {0, 1500, 1000, 2000, 1000, 500, 200, 200, 500, 1000}, // 09. Dramatic: 10 Steps
  {0, 2000, 1500, 1000, 2000, 1000, 1000, 1000, 1000}, // 10. Exhausted: 9 Steps  
  {0, 500, 500, 300, 200, 250, 200, 300, 250, 500, 500, 1000}, // 11. Rebel: 12 Steps
  {0, 1000, 300, 500, 300, 500, 1000, 500, 500, 200, 200, 250, 500, 1000}, // 12. Peekaboo: 14 Steps
  {0, 1000, 500, 300, 500, 300, 200, 500, 1000}, // 13. Nope: 9 Steps
  {0, 300, 200, 200, 200, 200, 200, 200, 250, 350, 250, 300, 500, 500, 1000}, // 14. Machine Gun: 15 Steps
  {0, 2000, 1500, 1000, 1500, 2000, 1000, 500, 250, 1000, 1000, 1500} // 15. Sleepy: 12 Steps
};

const uint8_t animMin = 0;
const uint8_t animMax = sizeof(animationPause) / sizeof(animationPause[0]);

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

// Light Sleep Mode
void enterSleep() {
  Serial.println("Entering sleep mode...");
  Serial.flush();  
  esp_sleep_enable_ext0_wakeup((gpio_num_t)Switch, 1);
  esp_deep_sleep_start();
}

void doAnimation() {
  if (millis() - lastAnimWait >= animationPause[animRng][animIndex]) {
    lastAnimWait = millis();
    stepperHeadAngle = animationStepperHead[animRng][animIndex] * (StepperHeadMax - StepperHeadMin) + StepperHeadMin;
    stepperPawAngle = animationStepperPaw[animRng][animIndex] * (StepperPawMax - StepperPawMin) + StepperPawMin;
    Serial.print("Animation step: ");
    Serial.print(animIndex + 1);
    Serial.print(" | Head: ");
    Serial.print(animationStepperHead[animRng][animIndex]);
    Serial.print(" | Paw: ");
    Serial.println(animationStepperPaw[animRng][animIndex]);
    animIndex++;      
    if (animationStepperHead[animRng][animIndex] == -1 || animationStepperPaw[animRng][animIndex] == -1) {    
      inAnimation = false;
      Serial.println("Animation finished");
      if (digitalRead(Switch) == LOW) {
        digitalWrite(StepperHeadEnablePin, false);
        enterSleep();
      }
    }      
  }
}

void checkSwitch() {
  if (millis() - lastSwitchTime >= switchWaitTime) {
    lastSwitchTime = millis();
    Serial.println("Waiting for switch press...");
    if (digitalRead(Switch) == HIGH) {
      digitalWrite(StepperHeadEnablePin, true);
      inAnimation = true;
      animIndex = 0;
      animRng = random(animMin, animMax);
      Serial.print("Selecting random animation from range: ");
      Serial.print(animMin);
      Serial.print(" to ");
      Serial.println(animMax - 1);
      Serial.print("Selected animation index: ");
      Serial.println(animRng);
    }
    else {        
      enterSleep();
    }
  }
}

void animationLoop() {
  if (inAnimation) {    
    doAnimation();      
  }
  else {
    checkSwitch();
  }  
}

void setup() {
  Serial.begin(9600);
  delay(100);
  Serial.println("Stepper Motor Control");
  pinMode(StepperHead, OUTPUT);
  pinMode(StepperHeadEnablePin, OUTPUT);
  pinMode(StepperPaw, OUTPUT);
  pinMode(Switch, INPUT_PULLDOWN);
}

void loop() {
  animationLoop();  
  stepperMove(StepperHead, stepperHeadAngle, &lastMoveStartStepperHead, &stepperHeadMoving);
  stepperMove(StepperPaw, stepperPawAngle, &lastMoveStartStepperPaw, &stepperPawMoving);
}




