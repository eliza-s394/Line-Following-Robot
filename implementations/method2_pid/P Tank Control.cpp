#include <Adafruit_MotorShield.h>
Adafruit_MotorShield AFMS = Adafruit_MotorShield();
Adafruit_DCMotor *M1 = AFMS.getMotor(2);
Adafruit_DCMotor *M2 = AFMS.getMotor(4);
/*
Purpose: proportional control algorithm of PID
Description: Incomplete functionality, see comments on line 109-111
Date Created: November 21, 2026
*/
// assigns IR sensor to a pin on the Arduino
int farLeft = A4;
int left = A3;
int middle = A2;
int right = A1;
int farRight = A0;

// assigns a position value to each IR sensor
// position values determined experimentally -> "directly" connected to the PWM error of the motors
//int farLeftPos = -60;
int leftPos = -30;
int middlePos = 0;
int rightPos = 30;
//int farRightPos = 60;
int lineAbsentBase;

int newValLeft;
int newValMiddle;
int newValRight;

// PID values
double kp; 
double kd;
double proportion;
double derivative;
int steeringValue;

// speed
int leftSpeed;
int rightSpeed;
int leftBaseSpeed;
int rightBaseSpeed; 

void setup() {
  Serial.println("Adafruit Motorshield v2 - DC Motor test!");

  if (!AFMS.begin()) 
  {         // create with the default frequency 1.6KHz
   // if (!AFMS.begin(1000)) {  // OR with a different frequency, say 1KHz
    Serial.println("Could not find Motor Shield. Check wiring.");
    while (1);
  }
  Serial.println("Motor Shield found.");


  // put your setup code here, to run once:
  pinMode(farLeft, INPUT);
  pinMode(left, INPUT);
  pinMode(middle, INPUT);
  pinMode(right, INPUT);
  pinMode(farRight, INPUT);
  Serial.begin(9600);
  Serial.println("hello");
  lineAbsentBase = 120;
  
  leftBaseSpeed = 100;
  rightBaseSpeed = 100;
  
  kp = 1; // when kp = 1, same as error (just truncated) -> kp just scales error the factor kp
  M1->setSpeed(rightBaseSpeed);
  M2->setSpeed(leftBaseSpeed);
  M1->run(FORWARD);
  M2->run(FORWARD);
  M1->run(RELEASE);
  M2->run(RELEASE);
  M1->run(BACKWARD);
  M2->run(BACKWARD);


}
void loop() {
  // read values of each IR sensor
  //int valFarLeft = analogRead(farLeft);
  int valLeft = constrain(analogRead(left),120,600);
  int valMiddle = constrain(analogRead(middle),120,600);
  int valRight = constrain(analogRead(right),120,600);
 // int valFarRight = analogRead(farRight);
  //Serial.print("valLeft");
  //Serial.println(valLeft);

  M1->run(FORWARD);
  M2->run(FORWARD);
  M1->setSpeed(leftSpeed*0.4);
  M2->setSpeed(rightSpeed*0.4);

/* //  Serial.print("farLeft: ");
  //Serial.println(analogRead(farLeft));
  Serial.print("left: ");
  Serial.println(valLeft);
  Serial.print("middle: ");
  Serial.println(valMiddle);
  Serial.print("right: ");
  Serial.println(valRight);
 // Serial.print("farRight: ");
 // Serial.println(analogRead(farRight));
  Serial.println("newRound");
  delay(4000);*/

/*Keeps Outside sensors at a high reading if middle sensor has not received input*/
  if (valMiddle > 300)
  {
  newValLeft = valLeft;
  newValRight = valRight;
  }
   else if(valLeft > newValLeft || valRight > newValRight)
    {
      newValLeft = valLeft;
      newValRight = valRight;
    }
   
   else
   {
    newValLeft = newValLeft;
    newValRight = newValRight;
   }
  

  
  // simulates analog readings from IR sensors
 /* valFarLeft = 30;
  valLeft = 30;
  valMiddle = 30; 
  valRight = 400;
  valFarRight = 34;*/
  
  // checks valid IR sensor readings; if below base threshold over white surface, 
  // sends reading to 0 as to avoid negative weights in weighted calculation
  //int newValFarLeft = check(valFarLeft, lineAbsentBase);
  //int newValLeft = check(valLeft, lineAbsentBase);
  int newValMiddle = check(valMiddle, lineAbsentBase);
  //int newValRight = check(valRight, lineAbsentBase);
  //int newValFarRight = check(valFarRight, lineAbsentBase);
  
  
  double weightedAvg;
  double errorPWM;
  double errorSpeedPercent;
  weightedAvg = calculateWeightedAvg(newValLeft-lineAbsentBase, newValMiddle-lineAbsentBase, newValRight-lineAbsentBase);
  errorPWM = weightedAvg;	
  
  steeringValue = proportionalControl(errorPWM);
  
  // if the line is to the left
  if (errorPWM < -0.5){
    M2->run(BACKWARD);
    M1->run(FORWARD);
  	leftSpeed = leftBaseSpeed + steeringValue;
    rightSpeed = rightBaseSpeed + steeringValue;
    M1->setSpeed(rightSpeed*0.4);
    M2->setSpeed(leftSpeed*0.1);
    //if (count == 1){ 
      /*
      count = 0: left is 154 and right is 55
      count = 1: left is 190 and right is 10
      
     - need to check that speed will never be more than 255 and less than 0
     - don't think need to worry about each time it will constantly add because inital reading will say move robot to steer left, IR sensors will
       pick up new readings and steeringValue should adjust accordingly; when reach middle though doesn't reset to original base speed
      
    Serial.println("new test");
    Serial.print("steeringValue");
    Serial.println(steeringValue);
    Serial.print("leftSpeed");
    Serial.println(leftBaseSpeed);
    Serial.print("rightSpeed");
    Serial.println(rightBaseSpeed);
    */
   // }
  }
  // if the line is to the right (or in the middle)
  // if line is in middle, steering value should be 0
  else if(errorPWM > 0.5)
  {
    M1->run(BACKWARD);
    M2->run(FORWARD);
    M1->setSpeed(rightSpeed*0.1);
    M2->setSpeed(leftSpeed*0.4);
  	leftSpeed = leftBaseSpeed + steeringValue;
    rightSpeed = rightBaseSpeed + steeringValue;
  }
  else
  {
   M1->run(FORWARD);
   M2->run(FORWARD);
   M1->setSpeed(rightBaseSpeed * 0.4);
   M2->setSpeed(leftBaseSpeed * 0.4);
  }
  
  Serial.print("leftSpeed");
  Serial.println(leftSpeed);
  Serial.print("rightSpeed");
  Serial.println(rightSpeed);

  
  
}

double calculateWeightedAvg(int valLeft, int valMiddle, int valRight){
  // parameters = the IR sensor readings = weights
  double sumOfWeights = valLeft + valMiddle + valRight;
  //double val1 = farLeftPos*valFarLeft;
  double val1 = leftPos*valLeft;
  double val2 = middlePos*valMiddle;
  double val3 = rightPos*valRight;
  //double val5 = farRightPos*valFarRight;
  double numerator = val1 + val2 + val3;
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

double prop(double errorBySpeedPercent){
	return kp*errorBySpeedPercent;
}

*/
