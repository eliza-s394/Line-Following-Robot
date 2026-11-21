/*
Purpose: uses TCRT5000 5 Channel digital IR sensors to program robot to follow a straight line
Date Created: November 20, 2026

Description: second success - robot starts moves forward on the white surface and when the MIDDLE IR sensor detects the line, robot starts
to follow the line. need to fix the motor speed constantly incrementing if IR sensor reads the line for multiple iterations; should only increment once and
reset when middle IR sensor detects the line. right now only one IR sensor can be active at a time -> will need to change if-else statements to 
just if statements when the line curves (so more than one IR sensor can be on at the same time)

The Approach: first tried to put the entire code inside void loop() of the previous version (first success) so it would only run if the middle 
sensor detected a black line which did not work (only true for a split second). to fix -> ended up creating a function followLine() to make code easier to read and added a sawLine variable so code 
runs when the middle IR sensor detects the line once 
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

bool isOnLine = false;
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
  leftMotor->run(BACKWARD);
  rightMotor->run(BACKWARD);
  if (digitalRead(middle)==0){
    sawLine = true;
  }
  if (sawLine){
    followLine();
  }
}

void followLine(){
  
  // if middle IR sensor reads black line
  if (digitalRead(middle) == 0){
    isOnLine = true;
    isRight = false;
    isLeft = false;
    speedLeft = 100; // base speed;
    speedRight = 100; // base speed;
  }
  else if (digitalRead(left) == 0){
    isOnLine = false;
    isRight = false;
    isLeft = true;
    // speedLeft = 100;
    speedRight += 30;
  }
  else if (digitalRead(right) == 0){
    isRight = true;
    isLeft = false;
    isOnLine = false;
    speedLeft += 30 ;
  }/*
  else{ // 
    Serial.print(isLeft);
    Serial.print(isOnLine);
    Serial.println(isRight);
    speedLeft = baseSpeedLeft;
    speedRight = baseSpeedRight;
    
  }
  */
  leftMotor->setSpeed(speedLeft);
  rightMotor->setSpeed(speedRight);
  while (isOnLine){
    Serial.println("in while loop");
    leftMotor->run(BACKWARD);
    rightMotor->run(BACKWARD);

    Serial.print("left_middle: ");
    Serial.println(speedLeft);
    Serial.print("right_middle: ");
    Serial.println(speedRight);
    
    if (digitalRead(middle) == 1){
      isOnLine = false;
    }
  }

  while (isLeft){
    leftMotor->run(BACKWARD);
    rightMotor->run(BACKWARD);
/*
    Serial.print("left_right: ");
    Serial.println(speedLeft);
    Serial.print("right_left: ");
    Serial.println(speedRight);
*/
    if(digitalRead(left)==1){
      isLeft = false;
    }
  }
  while (isRight){
    leftMotor->run(BACKWARD);
    rightMotor->run(BACKWARD);

    if(digitalRead(right)==1){
      isRight = false;
    }
  }

    Serial.print("leftWheel: ");
    Serial.println(speedLeft);
    Serial.print("rightWheel: ");
    Serial.println(speedRight);

  /*Serial.println("outside while loop");*/


}

  
 
      


