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
  if (!foundLine){
  findLine();
  }
  delay(200);
  Serial.println("End of runRobot");

}  // end of runRobot()

void findLine(){ 
  Serial.println("Finding line");
  delay(5000);
  Serial.println("Found line");
  foundLine = true; 
  digitalWrite(startLED, HIGH); 
  startTime = millis(); 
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
  isStopping = false;
  isStopped = true;

}
void stopRobot(){ 
  Serial.println("Stopped Robot");
 // delay(3000);
  digitalWrite(startLED, LOW); 
  digitalWrite(timer1LED, LOW); 
  digitalWrite(timer2LED, LOW); 

} 

void setTimer(){ 
//  Serial.println(timer1);
//  Serial.println(timer2);
//  Serial.println(defaultTimer);

  while (numStartPressed < 1){ 
    if(digitalRead(timerButton1) == 0){ 
  	  targetDuration = timer1; 
      Serial.print("Target Duration");
      Serial.println(targetDuration);
      digitalWrite(timer1LED, HIGH); 
      digitalWrite(timer2LED, LOW); 
      } 

    else if(digitalRead(timerButton2) == 0){ 
  	  targetDuration = timer2;
      Serial.print("Target Duration");
      Serial.println(targetDuration);
      digitalWrite(timer2LED, HIGH); 
      digitalWrite(timer1LED, LOW); 
     } 
     else if(digitalRead(resetButton) == 0){ 
      targetDuration = defaultTimer; 
      numStartPressed = 0; 
      Serial.print("Target Duration");
      Serial.println(targetDuration);
      digitalWrite(timer1LED, LOW); 
      digitalWrite(timer2LED, LOW); 
     } 
     else if(digitalRead(startButton) == 0){ 
      digitalWrite(startLED, HIGH); 
      delay(5000); 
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
      delay(3000); 
      digitalWrite(startLED, LOW); 
      numStartPressed += 1;
  	  isRunning = true;
    }
  }
} 

void setup() { 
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
  pinMode(buzzer, OUTPUT); 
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


} // end of loop()
