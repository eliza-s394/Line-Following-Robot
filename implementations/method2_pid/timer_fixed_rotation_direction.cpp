/* 
Purpose: This program  integrates of the push buttons, LEDs, and overall timer with the robot. 

Detailed Description: There are 4 push buttons: start, timer1, timer2, and reset. Each push button corresponds to a
different LED (startLED, timer1LED, timer2LED, and defaultLED). When the robot is powered on (i.e. Arduino), the user can 
set a timer for how long the robot will run after the initial detection of the line (toggle between timer1, timer2, and default timer). 
In this iteration, the reset button acts as a third timer by defaulting to a specific time. In addition, after the 
timer ends, the robot stops and the program is essentially over. The robot needs to be restarted and program needs to start 
from the beginning in order to have robot follow the line again.

Future Work: Change the default mode to the robot running continuously until manually stopped or shut off. Instead of 
robot shutting down after timer ends, include the option to run the robot again (e.g. if the start button is pressed a third time)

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


// assigns buttons to a pin on the Arduino
int startButton = 6; 
int timerButton1 = 5; 
int timerButton2 = 4; 
int resetButton = 3; 
 
// assigns LED correspondong to a push button to a pin on the Arduino
int startLED = 10; 
int timer1LED = 9; 
int timer2LED = 8; 
int defaultLED = 7;  

// sets each push button to correspond to a specific time
unsigned long timer1 = 30UL*1000; 
unsigned long timer2 = 45UL*1000; 
unsigned long defaultTimer = 60UL*1000; // if no push button is pressed, default timer is used

// variables for push button / timer logic
bool endOfTimer = false; 
bool foundLine = false; 
bool isRunning = false;
bool isStopped = false;
bool isStopping = false;
int numStartPressed = 0; 

unsigned long startTime; 
unsigned long runTime; 
unsigned long targetDuration; 

// buzzer
int buzzer = 11;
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
  M1->run(FORWARD);
  M2->run(FORWARD);
  M1->setSpeed(leftSpeed*0.4);
  M2->setSpeed(rightSpeed*0.4);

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

    /** DEBUGGING PURPOSES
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
  else{
  	leftSpeed = leftBaseSpeed - steeringValue;
    rightSpeed = rightBaseSpeed + steeringValue;
  }
  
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
  M1->setSpeed(rightBaseSpeed*0.7);
  M2->setSpeed(leftBaseSpeed*0.7);
  M1->run(FORWARD);
  M2->run(FORWARD);

  int valLeft = constrain(analogRead(left),119,600);
  int valMiddle = constrain(analogRead(middle)-130,119,600);
  int valRight = constrain(analogRead(right),119,600);

  if ((valLeft > 300) || (valMiddle > 300) || (valRight > 300)){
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
  digitalWrite(timer1LED, LOW); 
  digitalWrite(timer2LED, LOW); 
  digitalWrite(defaultLED, LOW);
} 


void setTimer(){ 
//  Serial.println(timer1);
//  Serial.println(timer2);
//  Serial.println(defaultTimer);
  targetDuration = defaultTimer;
  while (numStartPressed < 1){ 
    if(digitalRead(timerButton1) == 0){ 
  	  targetDuration = timer1; 
      Serial.print("Target Duration");
      Serial.println(targetDuration);
      digitalWrite(timer1LED, HIGH); 
      digitalWrite(timer2LED, LOW); 
      digitalWrite(defaultLED, LOW);
      } 

    else if(digitalRead(timerButton2) == 0){ 
  	  targetDuration = timer2;
      Serial.print("Target Duration");
      Serial.println(targetDuration);
      digitalWrite(timer2LED, HIGH); 
      digitalWrite(timer1LED, LOW); 
      digitalWrite(defaultLED, LOW);
     } 
     else if(digitalRead(resetButton) == 0){ 
      targetDuration = defaultTimer; 
      numStartPressed = 0; 
      Serial.print("Target Duration");
      Serial.println(targetDuration);
      digitalWrite(defaultLED, HIGH);
      digitalWrite(timer1LED, LOW); 
      digitalWrite(timer2LED, LOW); 
     } 
     else if(digitalRead(startButton) == 0){ 
      digitalWrite(startLED, HIGH); 
      delay(1500); 
      digitalWrite(startLED, LOW);
      numStartPressed += 1;  
     } 
  }  
  Serial.println("exit while loop");
  Serial.print("numStart Pressed");
  Serial.println(numStartPressed);
  Serial.print(digitalRead(startButton));
  while (numStartPressed == 1){
    if (digitalRead(startButton) == 0){
      Serial.println("isRunning now true");
      digitalWrite(startLED, HIGH); 
      delay(1500); 
      digitalWrite(startLED, LOW); 
      numStartPressed += 1;
  	  isRunning = true;
    }
  }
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


  // put your setup code here, to run once:
  pinMode(left, INPUT); 
  pinMode(middle, INPUT); 
  pinMode(right, INPUT); 
  pinMode(startButton, INPUT_PULLUP);
  pinMode(timerButton1, INPUT_PULLUP); 
  pinMode(timerButton2, INPUT_PULLUP);  
  pinMode(resetButton, INPUT_PULLUP); 
  pinMode(startLED, OUTPUT); 
  pinMode(timer1LED, OUTPUT); 
  pinMode(timer2LED, OUTPUT);
  pinMode(defaultLED, OUTPUT);
  pinMode(buzzer, OUTPUT); 
  pinMode(left, INPUT);
  pinMode(middle, INPUT);
  pinMode(right, INPUT);
  Serial.begin(9600);
  lineAbsentBase = 120;
  
  leftBaseSpeed = 100;
  rightBaseSpeed = 100;
  
  kp = 1.0; // when kp = 1, same as error (just truncated) -> kp just scales error the factor kp
  setTimer();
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
