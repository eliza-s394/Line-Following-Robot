/*
Purpose: uses TCRT5000 5 Channel digital IR sensors to program robot to follow a straight line
Date Created: November 15, 2026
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

void setup() {
  Serial.begin(9600);           // set up Serial library at 9600 bps


  if (!AFMS.begin()) {         // create with the default frequency 1.6KHz
  // if (!AFMS.begin(1000)) {  // OR with a different frequency, say 1KHz
    Serial.println("Could not find Motor Shield. Check wiring.");
    while (1);
  }
  Serial.println("Motor Shield found.");

  // Set the speed to start, from 0 (off) to 255 (max speed)
  leftMotor->setSpeed(80);
  rightMotor->setSpeed(80);

  // setup IR sensors
  pinMode(farLeft, INPUT);
  pinMode(left, INPUT);
  pinMode(middle, INPUT);
  pinMode(right, INPUT);
  pinMode(farRight, INPUT);
}

void loop() {
  uint8_t i;
  bool isOnLine = false;
  bool isLeft = false;
  bool isFarLeft = false;
  bool isRight = false;
  bool isFarRight = false;
  if (digitalRead(middle) == 0){
    isOnLine = true;
  }
  else{
    isOnLine = false;
    leftMotor->setSpeed(0);
    rightMotor->setSpeed(0);
  }
  while (isOnLine == true){
    Serial.println("in while loop");
    leftMotor->setSpeed(80);
    rightMotor->setSpeed(80);
    leftMotor->run(BACKWARD);
    rightMotor->run(BACKWARD);
      if (digitalRead(middle) == 1){
        isOnLine = false;
      }
  }
  Serial.println("outside while loop");


}
 



