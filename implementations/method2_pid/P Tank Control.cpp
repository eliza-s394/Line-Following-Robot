#include <Adafruit_MotorShield.h>
Adafruit_MotorShield AFMS = Adafruit_MotorShield();
Adafruit_DCMotor *M1 = AFMS.getMotor(2);
Adafruit_DCMotor *M2 = AFMS.getMotor(1);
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
  leftSpeed = leftBaseSpeed + steeringValue;
  rightSpeed = rightBaseSpeed + steeringValue;
  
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
  M1->setSpeed(rightSpeed*0.4);
  M2->setSpeed(leftSpeed*0.4);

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
   else if(valLeft > newValLeft && valLeft > newValRight)
    {
      newValLeft = valLeft;
      newValRight = newValRight;
    }
      else if(valRight > newValRight && valRight > newValLeft)
      {
       newValLeft = newValLeft;
       newValRight = valRight;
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
  if (errorPWM < -0.5)
  {
    M2->run(BACKWARD);
    M1->run(FORWARD);
    M1->setSpeed(rightSpeed*0.4);
    M2->setSpeed(leftSpeed*0.4);

  }
   // if the line is to the right
   else if(errorPWM > 0.5)
   {
     M1->run(BACKWARD);
     M2->run(FORWARD);
     M1->setSpeed(rightSpeed*0.4);
     M2->setSpeed(leftSpeed*0.4);

   }
     // if the line is in the middle
     else
     {
       M1->run(FORWARD);
       M2->run(FORWARD);
       M1->setSpeed(rightSpeed * 0.4);
       M2->setSpeed(leftSpeed * 0.4);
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
