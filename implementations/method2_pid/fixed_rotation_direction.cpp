/*
Name of Program: Fixed Rotation Direction; it is equivalent to "P Controller with 'Valve'"
Description: This program enables the robot to move smoothly along straight and curved lines. While the robot is able to follow 
turns greater than 90 degrees, the turns are wide compared to the Variable Rotation Direction Program.
*/

#include <Adafruit_MotorShield.h>
Adafruit_MotorShield AFMS = Adafruit_MotorShield();
Adafruit_DCMotor *M1 = AFMS.getMotor(4);
Adafruit_DCMotor *M2 = AFMS.getMotor(3);

// assigns IR sensor to a pin on the Arduino
int farLeft = A4;
int left = A3;
int middle = A2;
int right = A1;
int farRight = A0;

// assigns a position value to each IR sensor
// position values determined experimentally -> "directly" connected to the PWM error of the motors
int leftPos = -30;
int middlePos = 0;
int rightPos = 30;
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
  
  kp = 1.5; // when kp = 1, same as error (just truncated) -> kp just scales error the factor kp
  M1->setSpeed(rightBaseSpeed);
  M2->setSpeed(leftBaseSpeed);
  M1->run(FORWARD);
  M2->run(FORWARD);
  M1->run(RELEASE);
  M2->run(RELEASE);
}
int count = 0;

void loop() {
  // read values of each IR sensor

  int valLeft = constrain(analogRead(left),119,600);
  int valMiddle = constrain(analogRead(middle)-130,119,600);
  int valRight = constrain(analogRead(right),119,600);
  
  newValMiddle = valMiddle;
  
  M1->run(FORWARD);
  M2->run(FORWARD);
  M1->setSpeed(leftSpeed*0.5);
  M2->setSpeed(rightSpeed*0.5);

/* Used for troubleshooting
  Serial.print("left: ");
  Serial.println(newValLeft);
  Serial.print("middle: ");
  Serial.println(newValMiddle);
  Serial.print("right: ");
  Serial.println(newValRight);
  Serial.println("newRound");
*/

 // Keeps Outside sensors at a high reading if middle sensor has not received input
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
  
  // simulates analog readings from IR sensors; used for troubleshooting
 /* valFarLeft = 30;
  valLeft = 30;
  valMiddle = 30; 
  valRight = 400;
  valFarRight = 34;*/
  
  double weightedAvg;
  double errorPWM;
  double errorSpeedPercent;
  weightedAvg = calculateWeightedAvg(newValLeft-lineAbsentBase, newValMiddle-lineAbsentBase, newValRight-lineAbsentBase);
  errorPWM = weightedAvg;	
  Serial.println(errorPWM);
  steeringValue = proportionalControl(errorPWM);

  
  // if the line is to the left
  if (errorPWM < 0){
  	leftSpeed = leftBaseSpeed - steeringValue;
    rightSpeed = rightBaseSpeed + steeringValue;
  }
	  
  // if the line is to the right (or in the middle)
  // if line is in middle, steering value should be 0
  else{
  	leftSpeed = leftBaseSpeed + steeringValue;
    rightSpeed = rightBaseSpeed - steeringValue;
  }
  
  /*Serial.print("leftSpeed");
  Serial.println(leftSpeed);
  Serial.print("rightSpeed");
  Serial.println(rightSpeed);*/
  
}

double calculateWeightedAvg(int valLeft, int valMiddle, int valRight){
  Serial.print("valLeft");
  Serial.println(valLeft);
  // parameters = the IR sensor readings = weights
  double sumOfWeights = valLeft + valMiddle + valRight;
  double val1 = leftPos*valLeft;
  double val2 = middlePos*valMiddle;
  double val3 = rightPos*valRight;
  double numerator = val1 + val2 + val3;
  double weightedAvg = numerator / sumOfWeights;
  return weightedAvg;
}

double proportionalControl(double errorPWM){
  int prop = static_cast<int>(kp*errorPWM);
  if (prop < 0){
  	return -prop;
  }
  return prop;
}
