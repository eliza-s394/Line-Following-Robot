/*
Purpose: uses TCRT5000 5 Channel digital IR sensors to program robot to follow a straight and curved line (follow the line when there is a turn)
Date Created: November 20, 2026

Description: this document is in progress and needs work on

The Approach: changed if-else statements to if-statements, deleted while loop, and plan to create ir sensor objects
*/

#include <Adafruit_MotorShield.h>

// Create the motor shield object with the default I2C address
Adafruit_MotorShield AFMS = Adafruit_MotorShield();
// Or, create it with a different I2C address (say for stacking)
// Adafruit_MotorShield AFMS = Adafruit_MotorShield(0x61);

// Select which 'port' M1, M2, M3 or M4. In this case, M1
Adafruit_DCMotor *leftMotor = AFMS.getMotor(1);
Adafruit_DCMotor *rightMotor = AFMS.getMotor(2);
// You can also make another motor on port M2
//Adafruit_DCMotor *myOtherMotor = AFMS.getMotor(2);

// connect IR sensor to digital pins
int farRight = 3;
int right = 4;
int middle = 5;
int left = 6;
int farLeft = 7;

int baseSpeedLeft = 103;
int baseSpeedRight = 100;
int speedLeft = 103; // base speed;
int speedRight = 100; // base speed;

bool isMiddle = false;
bool isLeft = false;
bool isFarLeft = false;
bool isRight = false;
bool isFarRight = false;

bool sawLine = false;

void setup() {
  Serial.begin(9600);           // set up Serial library at 9600 bps


  if (!AFMS.begin()) {         // create with the default frequency 1.6KHz
  // if (!AFMS.begin(1000)) {  // OR with a different frequency, say 1KHz
    Serial.println("Could not find Motor Shield. Check wiring.");
    while (1);
  }
  Serial.println("Motor Shield found.");

  // Set the speed to start, from 0 (off) to 255 (max speed)
  leftMotor->setSpeed(speedLeft);
  rightMotor->setSpeed(speedRight);

  // setup IR sensors
  pinMode(farLeft, INPUT);
  pinMode(left, INPUT);
  pinMode(middle, INPUT);
  pinMode(right, INPUT);
  pinMode(farRight, INPUT);
}

void loop() {
  // uint8_t i;
  //leftMotor->run(BACKWARD);
  //rightMotor->run(BACKWARD);
  if (digitalRead(middle)==0){
    sawLine = true;
  }
  if (sawLine){
   // followLine();
   leftMotor->run(RELEASE);
   rightMotor->run(RELEASE);
  }
}

void followLine(){
  

  if (digitalRead(middle) == 0){
    isMiddle = true;
  }
  else {
    isMiddle = false;
  }

  if (digitalRead(left) == 0){
    isLeft = true;
  }
  else {
    isLeft = false;
  }

  if (digitalRead(right) == 0){
    isRight = true;
  }
  else{
    isRight = false;
  }

  if (isMiddle && !isRight && !isLeft){
   speedLeft = baseSpeedLeft;
   speedRight = baseSpeedRight;

  }
  else{
    // 
  }


}






  
 