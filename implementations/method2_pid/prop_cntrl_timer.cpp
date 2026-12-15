#include <Adafruit_MotorShield.h> 

Adafruit_MotorShield AFMS = Adafruit_MotorShield(); 
Adafruit_DCMotor *M1 = AFMS.getMotor(2); 
Adafruit_DCMotor *M2 = AFMS.getMotor(1); 

// assigns IR sensor to a pin on the Arduino 
int left = A3; 
int middle = A2; 
int right = A1; 

// assigns a position value to each IR sensor 
// position values determined experimentally -> "directly" connected to the PWM error of the motors 
int leftPos = -30; 
int middlePos = 0; 
int rightPos = 30; 

int valLeft; 
int valMiddle; 
int valRight;

// PID values 
double kp;  
double kd;
double proportion; 
double derivative;
int steeringValue; 
unsigned long lastTime; 
 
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
int timer1 = 30*1000; 
int timer2 = 45*1000; 
int defaultTimer = 60*1000; // if no push button is pressed, default timer is used

bool endOfTimer = false; 
bool foundLine = false; 
bool isRunning = false;

unsigned long startTime; 
unsigned long runTime; 
int targetDuration; 


void setup() { 
  Serial.println("Adafruit Motorshield v2 - DC Motor test!"); 
  if (!AFMS.begin())  
  {         // create with the default frequency 1.6KHz 

   // if (!AFMS.begin(1000)) {  // OR with a different frequency, say 1KHz 
    Serial.println("Could not find Motor Shield. Check wiring."); 
    while (1); 
  } 
  Serial.println("Motor Shield found.");

  pinMode(left, INPUT); 
  pinMode(middle, INPUT); 
  pinMode(right, INPUT); 

  pinMode(timerButton1, INPUT_PULLUP); 
  pinMode(timerButton2, INPUT_PULLUP);  
  pinMode(resetButton, INPUT_PULLUP); 
  pinMode(startLED, OUTPUT); 
  pinMode(timer1LED, OUTPUT); 
  pinMode(timer2LED, OUTPUT); 
  Serial.begin(9600); 

  
  leftBaseSpeed = 100; 
  rightBaseSpeed = 100; 

  
  kp = 1; // when kp = 1, same as error (just truncated) -> kp just scales error the factor kp 
  kd = 1;
  lastTime = 0;
  
  setTimer(); 
} // end of setup()

void loop() { 
  if (isRunning){ 
     runRobot();  
  } 
  if (checkIfLineLost() || checkIfTimerEnded()){ 
  	isRunning = false; 
    stopRobot(); 
 }  

} // end of loop()


void runRobot(){ 
  int lineAbsentBase = 120; // highest possible reading for white 
  int lineDetectedThres = 600; // lowest possible reading for black  

  // read values of each IR sensor 
  valLeft = constrain(analogRead(left),lineAbsentBase,lineDetectedThres); 
  valMiddle = constrain(analogRead(middle),lineAbsentBase,lineDetectedThres); 
  valRight = constrain(analogRead(right), lineAbsentBase,lineDetectedThres); 

  findLine();

  M1->setSpeed(rightSpeed*0.4); 
  M2->setSpeed(leftSpeed*0.4); 
  
  /*Keeps Outside sensors at a high reading if middle sensor has not received input*/ 
  int newValMiddle; 
  int newValRight; 
  int newValLeft; 

  if (valMiddle > 300) 
  { 
   newValLeft = valLeft; 
   newValRight = valRight; 
  } 
  else if(valLeft > newValLeft && 200 > newValRight) 
  { 
     newValLeft = valLeft; 
     newValRight = newValRight; 
  } 
  else if(valRight > newValRight && 200 > newValLeft) 
  {
       newValLeft = newValLeft; 
       newValRight = valRight; 
  } 

  newValMiddle = valMiddle;
  double weightedAvg; 
  double errorPWM; 
  double errorSpeedPercent; 

  unsigned long currentTime = millis();
  lastTime = currentTime;

  weightedAvg = calculateWeightedAvg(newValLeft-lineAbsentBase, newValMiddle-lineAbsentBase, newValRight-lineAbsentBase);   
  errorPWM = weightedAvg;

  steeringValue = proportionalControl(errorPWM); 

  
  // if the line is to the left 
  if (errorPWM < -15) 
  { 
    M2->run(BACKWARD); 
    M1->run(FORWARD); 
    M1->setSpeed(rightSpeed*0.4); 
    M2->setSpeed(leftSpeed*0.4); 
  } 

   // if the line is to the right 
   else if(errorPWM > 15) 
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

}  // end of runRobot()

void findLine(){ 
  M1->run(FORWARD); 
  M2->run(FORWARD); 
  if ((valMiddle) > 300){ 
    foundLine = true; 
    digitalWrite(startLED, HIGH); 
    startTime = millis(); 
  } 

} // end of findLine()

bool checkIfTimerEnded(){ 
  runTime= millis() - startTime; 
  if (targetDuration < runTime){
    return true; 
  }
  return false;
} // end of checkIfTimerEnded

bool checkIfLineLost(){ 
   int startTimeLostLine; 
   int timeLineLost;  
   if ((valLeft && valMiddle && valRight) < 150){ 
       startTimeLostLine = millis(); 
   } 

  while ((valLeft && valMiddle && valRight) < 150){ 
  	timeLineLost = millis() - startTimeLostLine; 
      if (timeLineLost > (10*1000)){ 
        return true; 
        } 
  } 
  return false; 

} // end of checkifLineLost

/* TO DO: 
// IF LINE LOST, HAVE ROBOT STOP AND TRY TO FIND LINE. PAUSE TIMER. 
// IF DON’T TRY TO FIND LINE, HAVE ROBOT STOP AND SHUT OFF 
// CALCULATE ROUGH DISTANCE TRAVELED SINCE THE TIME IT LOST THE LINE 
// TURN 180 DEGREES, TRAVEL IN THAT DIRECTION FOR SAME NUMBER OF SEC IT HAD LOST THE LINE 
// STOP 
// CHECK ALL FOUR DIRECTIONS 
// IF NOT FOUND LINE, SHUT DONW 
*/

void stopRobot(){ 
  int n = leftSpeed;  
  int m = rightSpeed; 
  bool isStopped = false; 
  for (int i = n; i > 0; i -= 30){ 
    if ((rightSpeed-i) <= 0){ 
      M1->setSpeed(0); 
    }
    else{ 
      M1->setSpeed(rightSpeed-i); 
    } 
  }  
  for (int j = n; j > 0; j -= 30){ 
    if ((leftSpeed-j) <= 0){ 
      M2->setSpeed(0);            
    } 
    else{ 
      M2->setSpeed(leftSpeed-j); 
    } 
  } 

  if (isStopped){ 
    M1->run(RELEASE); 
    M2->run(RELEASE); 
  } 
  else{ 
    M1->run(FORWARD); 
    M2->run(FORWARD); 
  } 

  digitalWrite(startLED, LOW); 
  digitalWrite(timer1LED, LOW); 
  digitalWrite(timer2LED, LOW); 
} 

void setTimer(){ 
  int numStartPressed = 0; 
  while (numStartPressed < 2) { 
    if(digitalRead(timerButton1) == 0){ 
  	  targetDuration = timer1; 
      digitalWrite(timer1LED, HIGH); 
      digitalWrite(timer2LED, LOW); 
      } 

    else if(digitalRead(timerButton2) == 0){ 
  	  targetDuration = timer2;
      digitalWrite(timer2LED, HIGH); 
      digitalWrite(timer1LED, LOW); 
     } 
     else if(digitalRead(resetButton) == 0){ 
      targetDuration = defaultTimer; 
      numStartPressed = 0; 
      digitalWrite(timer1LED, LOW); 
      digitalWrite(timer2LED, LOW); 
     } 
     else if(digitalRead(startButton) == 0){ 
      digitalWrite(startLED, HIGH); 
      delay(200); 
      digitalWrite(startLED, LOW); 
      numStartPressed += 1;  
     } 
  } 
  if (digitalRead(startButton) == 0) { 
    digitalWrite(startLED, HIGH); 
      delay(200); 
      digitalWrite(startLED, LOW); 
  	  isRunning = true; 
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
} // end of calculateWeighteAvg()



double proportionalControl(double errorPWM){ 
  int prop = static_cast<int>(kp*errorPWM); 
  if (prop < 0){ 
    return -prop; 
  } 
  return prop; 
} // end of proportionalControl()

/*double derivativeControl(double newError, newTime){
  int deltaError= newError - lastError;
  unsigned long deltaT = newTime - lastTime;
  deriv = deltaError/deltaT
  return static_cast<int>(kd*deriv);
}

double integralControl(double errorPWM){
  integral += errorPWM *dt;
  ki*integral;
}
 

 */
