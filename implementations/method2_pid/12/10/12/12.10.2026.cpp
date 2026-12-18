/*
Name of Program: Variable Rotation Direction And Fixed Rotation Direction (version history associated with "P Tank Control" commits
Description: Ideal implementation of both variable rotation direction and fixed rotation direction. On straight and curves lines robot 
should correct itself by increasing the speed of one motor and decreasing the speed of the other. On sharp turns (detected by a high 
error), robot should correct itself by reversing the direction of one motor to turn. This program was tested but never fully implemented 
successfully
*/
#include <Adafruit_MotorShield.h>
Adafruit_MotorShield AFMS = Adafruit_MotorShield();
Adafruit_DCMotor *rightMotor = AFMS.getMotor(4);
Adafruit_DCMotor *leftMotor = AFMS.getMotor(3);

// assigns IR sensor to a pin on the Arduino
int left = A3;
int middle = A2;
int right = A1;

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
double proportion;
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
  pinMode(left, INPUT);
  pinMode(middle, INPUT);
  pinMode(right, INPUT);
  Serial.begin(9600);
  lineAbsentBase = 60;
  
  leftBaseSpeed = 100;
  rightBaseSpeed = 100;
  
  kp = 1; // when kp = 1, same as error (just truncated) -> kp just scales error the factor kp
  rightMotor->setSpeed(rightBaseSpeed);
  leftMotor->setSpeed(leftBaseSpeed);
  rightMotor->run(BACKWARD);
  leftMotor->run(BACKWARD);
  rightMotor->run(RELEASE);
  leftMotor->run(RELEASE);
  rightMotor->run(FORWARD);
  leftMotor->run(FORWARD);




}
void loop() {
  // read values of each IR sensor
  int valLeft = constrain(analogRead(left),60,400);
  int valMiddle = constrain(analogRead(middle),60,400);
  int valRight = constrain(analogRead(right),60,400);

  // Used for troubleshooting
  Serial.print("left: ");
  Serial.println(valLeft);
  Serial.print("middle: ");
  Serial.println(valMiddle);
  Serial.print("right: ");
  Serial.println(valRight);
 
  

/*Keeps Outside sensors at a high reading if middle sensor has not received input*/
  if (valMiddle > 200)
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
  
  // checks valid IR sensor readings; if below base threshold over white surface, 
  int newValMiddle = check(valMiddle, lineAbsentBase);
  
  
  double weightedAvg;
  double errorPWM;
  double errorSpeedPercent;
  weightedAvg = calculateWeightedAvg(newValLeft-lineAbsentBase, newValMiddle-lineAbsentBase, newValRight-lineAbsentBase);
  errorPWM = weightedAvg;
  Serial.print("errorPWM");	
  Serial.println(errorPWM);
  steeringValue = proportionalControl(errorPWM);
  Serial.print("steeringValue");	
  Serial.println(steeringValue);
  // variable rotation direction, if the line is to the left for sharp angle
  if (errorPWM < -15){
    rightMotor->run(FORWARD);
    leftMotor->run(BACKWARD);
  	leftSpeed = steeringValue*3;
    rightSpeed = steeringValue*3;
    rightMotor->setSpeed(rightSpeed);
    leftMotor->setSpeed(leftSpeed);
   
  }
  // variable rotation direction, if line is to the right for sharp angle
  else if(errorPWM > 15)
  {
    rightMotor->run(BACKWARD);
    leftMotor->run(FORWARD);
    
  	leftSpeed = steeringValue*3;
    rightSpeed = steeringValue*3;
    rightMotor->setSpeed(rightSpeed);
    leftMotor->setSpeed(leftSpeed);
  }
  // fixed rotation direction, if line to left for straight & curved lines
  else if(errorPWM < 0)
  {
  leftSpeed = leftBaseSpeed - steeringValue;
  rightSpeed = rightBaseSpeed + steeringValue;
   rightMotor->run(FORWARD);
   leftMotor->run(FORWARD);
   rightMotor->setSpeed(rightSpeed*0.7);
   leftMotor->setSpeed(leftSpeed*0.7);
  }
  // fixed rotation direction, if line to right for straight & curved lines
  else if(errorPWM > 0)
  {
   leftSpeed = leftBaseSpeed + steeringValue;
   rightSpeed = rightBaseSpeed - steeringValue;
   rightMotor->run(FORWARD);
   leftMotor->run(FORWARD);
   rightMotor->setSpeed(rightSpeed*0.7);
   leftMotor->setSpeed(leftSpeed*0.7);
  }
  
  Serial.print("leftSpeed");
  Serial.println(leftSpeed);
  Serial.print("rightSpeed");
  Serial.println(rightSpeed);
  Serial.println("------------------");
 //delay(1000);

  
  
}

double calculateWeightedAvg(int valLeft, int valMiddle, int valRight){
  // parameters = the IR sensor readings = weights
  double sumOfWeights = valLeft + valMiddle + valRight;
  double val1 = leftPos*valLeft;
  double val2 = middlePos*valMiddle;
  double val3 = rightPos*valRight;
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



