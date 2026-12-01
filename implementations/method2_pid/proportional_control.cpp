/*
This is a test sketch for the Adafruit assembled Motor Shield for Arduino v2
It won't work with v1.x motor shields! Only for the v2's with built in PWM
control

For use with the Adafruit Motor Shield v2
---->	http://www.adafruit.com/products/1438
*/

#include <Adafruit_MotorShield.h>

// Create the motor shield object with the default I2C address
Adafruit_MotorShield AFMS = Adafruit_MotorShield();
// Or, create it with a different I2C address (say for stacking)
// Adafruit_MotorShield AFMS = Adafruit_MotorShield(0x61);

// Select which 'port' M1, M2, M3 or M4. In this case, M1
Adafruit_DCMotor *leftMotor = AFMS.getMotor(2);
Adafruit_DCMotor *rightMotor = AFMS.getMotor(1);
// You can also make another motor on port M2
//Adafruit_DCMotor *myOtherMotor = AFMS.getMotor(2);
/*
Purpose: proportional control algorithm of PID
Description: Incomplete functionality, see comments on line 109-111
Date Created: November 21, 2026

*/
// assigns IR sensor to a pin on the Arduino
int farLeft = A0;
int left = A1;
int middle = A2;
int right = A3;
int farRight = A4;

// assigns a position value to each IR sensor
// position values determined experimentally -> "directly" connected to the PWM error of the motors
int farLeftPos = -60;
int leftPos = -30;
int middlePos = 0;
int rightPos = 30;
int farRightPos = 60;
int lineAbsentBase;

// PID values
double kp; 
double kd;
double proportion;
double derivative;
int steeringValue;

// speed
int leftSpeed;
int rightSpeed;
int leftBaseSpeed = 100;
int rightBaseSpeed = 100;


double calculateWeightedAvg(int valFarLeft, int valLeft, int valMiddle, int valRight, int valFarRight){
  // parameters = the IR sensor readings = weights
  double sumOfWeights = valFarLeft + valLeft + valMiddle + valRight + valFarRight;
  double val1 = farLeftPos*valFarLeft;
  double val2 = leftPos*valLeft;
  double val3 = middlePos*valMiddle;
  double val4 = rightPos*valRight;
  double val5 = farRightPos*valFarRight;
  double numerator = val1 + val2 + val3 + val4 + val5;
  double weightedAvg = numerator / sumOfWeights;
  return weightedAvg;
}

// checks if IR sensor is below the base threshold
double check(int val, int base){
  if (val < base){
  	return base;
  }
  return val;
}

double proportionalControl(double errorPWM){
  int prop = static_cast<int>(kp*errorPWM);
  if (prop < 0){
  	return -prop;
  }
  return prop;
}

/*
// converts PWM to % (0 to 1)
double speedByPercent(double speedPWM){
  return(speedPWM/255);
}

// converts % to PWM (PWM can only be an integer value)
int speedByPWM(double speedPercent){
  static_cast<int>(speedPercent*255);
}

double prop(double errorBySpeedPercent){
	return kp*errorBySpeedPercent;
}

*/




void setup() {
  Serial.begin(9600);           // set up Serial library at 9600 bps


  if (!AFMS.begin()) {         // create with the default frequency 1.6KHz
  // if (!AFMS.begin(1000)) {  // OR with a different frequency, say 1KHz
    Serial.println("Could not find Motor Shield. Check wiring.");
    while (1);
  }
  Serial.println("Motor Shield found.");

  // Set the speed to start, from 0 (off) to 255 (max speed)

  // setup IR sensors
  pinMode(farLeft, INPUT);
  pinMode(left, INPUT);
  pinMode(middle, INPUT);
  pinMode(right, INPUT);
  pinMode(farRight, INPUT);
  kp=1;
}

void loop() {
  // read values of each IR sensor
 // int valFarLeft = 0;
  //int valLeft = analogRead(left);
  //int valMiddle= analogRead(middle);
  //int valFarRight = 0;
  //int valRight = analogRead(right);
  
   // simulates analog readings from IR sensors
  int valFarLeft = 0;
  int valLeft = 35;
  int valMiddle = 44; 
  int valRight = 400;
  int valFarRight = 0;
/*
   Serial.print("farLeft: ");
  Serial.println(analogRead(farLeft));
  Serial.print("left: ");
  Serial.println(analogRead(left));
  Serial.print("middle: ");
  Serial.println(analogRead(middle));
  Serial.print("right: ");
  Serial.println(analogRead(right));
  Serial.print("farRight: ");
  Serial.println(analogRead(farRight));
  Serial.println("newRound");
  delay(4000);

*/
  
  // simulates analog readings from IR sensors

  
  // checks valid IR sensor readings; if below base threshold over white surface, 
  // sends reading to 0 as to avoid negative weights in weighted calculation
  int newValFarLeft = check(valFarLeft, lineAbsentBase);
  int newValLeft = check(valLeft, lineAbsentBase);
  int newValMiddle = check(valMiddle, lineAbsentBase);
  int newValRight = check(valRight, lineAbsentBase);
  int newValFarRight = check(valFarRight, lineAbsentBase);
  
  double weightedAvg;
  double errorPWM;
  double errorSpeedPercent;
  weightedAvg = calculateWeightedAvg(newValFarLeft-lineAbsentBase, newValLeft-lineAbsentBase, newValMiddle-lineAbsentBase, newValRight-lineAbsentBase, newValFarRight-lineAbsentBase);
  errorPWM = weightedAvg;	
  Serial.print("errorPWM: ");
  Serial.println(errorPWM);
  
  steeringValue = proportionalControl(errorPWM);
  Serial.print("steeringVal: ");
  Serial.println(steeringValue);
      leftMotor->run(FORWARD);   
      rightMotor->run(FORWARD);


  // if the line is to the left
  if (errorPWM < 0){
 
  delay(4000);
  leftBaseSpeed += steeringValue;
  rightBaseSpeed -= steeringValue; 
  //leftMotor->setSpeed(leftBaseSpeed*1.5);
 // rightMotor->setSpeed(rightBaseSpeed*1.5);
    
       }  
  
    /*
      count = 0: left is 154 and right is 55
      count = 1: left is 190 and right is 10
      
     - need to check that speed will never be more than 255 and less than 0
     - don't think need to worry about each time it will constantly add because inital reading will say move robot to steer left, IR sensors will
       pick up new readings and steeringValue should adjust accordingly; when reach middle though doesn't reset to original base speed
      */
    
    /*    Serial.println("new test");
    Serial.print("steeringValue");
    Serial.println(steeringValue);
    Serial.print("leftSpeed");
    Serial.println(leftBaseSpeed);
    Serial.print("rightSpeed");
    Serial.println(rightBaseSpeed);
    } */
  // if the line is to the right (or in the middle)
  // if line is in middle, steering value should be 0
  else if (errorPWM > 0){
  leftSpeed = leftBaseSpeed - steeringValue;
  rightSpeed = rightBaseSpeed + steeringValue; 
   leftMotor->setSpeed(leftSpeed);
  rightMotor->setSpeed(rightSpeed);
  leftMotor->run(FORWARD);
  rightMotor->run(FORWARD);
  Serial.print("rightSpeed: ");
  Serial.println(leftSpeed);
  Serial.print("leftSpeed: ");
  Serial.println(rightSpeed);
  //leftMotor->setSpeed(leftBaseSpeed*1.5);
 // rightMotor->setSpeed(rightBaseSpeed*1.5);
    
  }

  


}
  
 
      




