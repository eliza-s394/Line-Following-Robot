/*
Description: This program scales back the timer_fixed_diection program to just a two LEDs, a buzzer, and a push button. 
This program was written to reduce the overall power required to run the robot. In this program, one LED turns on 
during the initialization phase. The robot starts and moves to the line when the user presses the push button. 
This turns off the initLED and turns on the startLED. The robot runs for a set time, hard-coded into the program. When the timer ends, 
the buzzer goes off. 
*/
#include <Adafruit_MotorShield.h>
Adafruit_MotorShield AFMS = Adafruit_MotorShield();
Adafruit_DCMotor *M1 = AFMS.getMotor(4);
Adafruit_DCMotor *M2 = AFMS.getMotor(3);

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
 
// assigns LED correspondong to a push button to a pin on the Arduino
int startLED = 7;
int initLED = 6; 
int startButton = 5;

// sets each push button to correspond to a specific time
unsigned long defaultTimer = 30UL*1000; // if no push button is pressed, default timer is used

// variables for push button / timer logic
bool endOfTimer = false; 
bool foundLine = false; 
bool isRunning = false;
bool isStopped = false;
bool isStopping = false;
bool startNotPressed = true;

unsigned long startTime; 
unsigned long runTime; 
unsigned long targetDuration; 

// buzzer
int buzzer = 8;
int noteA = 440;

void runRobot(){ 
  Serial.println("Running Robot");
  while (!foundLine){
    findLine();
  }

  // read values of each IR sensor
  int valLeft = constrain(analogRead(left),119,600);
  int valMiddle = constrain(analogRead(middle)-130,119,600);
  int valRight = constrain(analogRead(right),119,600);
  /* DEBUGGING PURPOSES
  Serial.print("valLeft");
  Serial.println(valLeft);
  Serial.print("valRight: ");
  Serial.println(valRight);
  */
  
  newValMiddle = valMiddle;

 /* DEBUGGING PURPOSES
  Serial.print("left: ");
  Serial.println(newValLeft);
  Serial.print("middle: ");
  Serial.println(newValMiddle);
  Serial.print("right: ");
  Serial.println(newValRight);
  */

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
  
  /* DEBUGGING PURPOSES
  Simulates anlog readings from IR sensors
  valFarLeft = 30;
  valLeft = 30;
  valMiddle = 30; 
  valRight = 400;
  valFarRight = 34;*/
  
  double weightedAvg;
  double errorPWM;
  double errorSpeedPercent;
  weightedAvg = calculateWeightedAvg(newValLeft-lineAbsentBase, newValMiddle-lineAbsentBase, newValRight-lineAbsentBase);
  errorPWM = weightedAvg;	
  // Serial.println(errorPWM);
  steeringValue = proportionalControl(errorPWM);

  
  // if the line is to the left
  if (errorPWM < 0){
  	leftSpeed = leftBaseSpeed + steeringValue;
    rightSpeed = rightBaseSpeed - steeringValue;
  }
  // if the line is to the right (or in the middle)
  // if line is in middle, steering value should be 0
  else{
  	leftSpeed = leftBaseSpeed - steeringValue;
    rightSpeed = rightBaseSpeed + steeringValue;
  }
  M1->run(FORWARD);
  M2->run(FORWARD);
  M1->setSpeed(leftSpeed*0.4);
  M2->setSpeed(rightSpeed*0.4);
  /* DEBUGGING PURPOSES
  Serial.print("leftSpeed");
  Serial.println(leftSpeed);
  Serial.print("rightSpeed");
  Serial.println(rightSpeed);
  */
  Serial.println("End of runRobot");


}  // end of runRobot()

void findLine(){ 
  Serial.println("Finding line");
  M1->setSpeed(rightBaseSpeed*0.6);
  M2->setSpeed(leftBaseSpeed*0.6);
  M1->run(FORWARD);
  M2->run(FORWARD);

  int valLeft = constrain(analogRead(left),119,600);
  int valMiddle = constrain(analogRead(middle)-130,119,600);
  int valRight = constrain(analogRead(right),119,600);

  if (valMiddle > 300){
    Serial.println("Found Line");
    foundLine = true;
    digitalWrite(startLED, HIGH);
    startTime = millis();
  }
} 

bool checkIfTimerEnded(){ 
  runTime= millis() - startTime; 
  Serial.println("checkIfEnded");
  if (targetDuration < runTime){
    return true; 
  }
  return false;
} // end of checkIfTimerEnded

void stoppingRobot(){
  Serial.println("Stopping Robot");
  for (int i = 0.4; i > 0; i-=0.01){
    M1->setSpeed(rightSpeed*i);
    M2->setSpeed(leftSpeed*i);
    M1->run(FORWARD);
    M2->run(FORWARD);
    delay(200);
  }
  isStopping = false;
  isStopped = true;
}

void stopRobot(){ 
  M1->setSpeed(0);
  M2->setSpeed(0);
  M1->run(RELEASE);
  M2->run(RELEASE); 
  digitalWrite(startLED, LOW);
} 


void setup() {
  Serial.println("Adafruit Motorshield v2 - DC Motor test!");
  
  if (!AFMS.begin()) 
  {         // create with the default frequency 1.6KHz
   // if (!AFMS.begin(1000)) {  // OR with a different frequency, say 1KHz
    Serial.println("Could not find Motor Shield. Check wiring.");
    while (1);
  }
  Serial.println("Motor Shield found.");

  pinMode(initLED, OUTPUT);
  digitalWrite(initLED, HIGH);
  // put your setup code here, to run once:
  pinMode(left, INPUT); 
  pinMode(middle, INPUT); 
  pinMode(right, INPUT); 
  pinMode(startButton, INPUT_PULLUP);
  pinMode(startLED, OUTPUT); 
  pinMode(buzzer, OUTPUT); 
  pinMode(left, INPUT);
  pinMode(middle, INPUT);
  pinMode(right, INPUT);
  Serial.begin(9600);
  lineAbsentBase = 120;
  
  leftBaseSpeed = 100;
  rightBaseSpeed = 100;
  
  kp = 1.0; // when kp = 1, same as error (just truncated) -> kp just scales error the factor kp
  targetDuration = defaultTimer; // set timer
  while (startNotPressed){
    if (digitalRead(startButton) == 0){
      digitalWrite(initLED, LOW);
      pinMode(startButton, OUTPUT);
      isRunning = true;
      startNotPressed = false;
    }
  }
  digitalWrite(initLED, LOW);

} // end of setup()

void loop() {
   if (isRunning){ 
     runRobot();  
    if (checkIfTimerEnded()){ 
  	  isRunning = false; 
      isStopping = true;
    } 
  } 
  else if (isStopping){
    stoppingRobot();
    tone(buzzer, noteA, 500);
  }
  else if (isStopped){
    stopRobot();
  } 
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

