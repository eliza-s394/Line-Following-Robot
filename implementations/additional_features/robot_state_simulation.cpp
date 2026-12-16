/* 
** Simulated in TinkerCAD and then built the circuit. 
** Serves as a general simulation. 
** Program lights up different LEDs to reflect the state of the robot (initializing, 
   initialized, running, and finished/completed; only one LED lights up at a time
** Push buttons set how long LED lights up (i.e. how long robot will run for). 
*  Does not include a default state, if include default state would most likely want to include a reset button
*  Right now programmed so once select a time, cannot change it 
*  Probably should add logic to make sure start push button can't be pressed multiple times
** Need to edit and clean it up, but logic works; learned how millis() function works and pull-up pins of the Arduino
*/

int initLED = 13;  // blue LED (lights up when void setup() runs)
int initCompletedLED = 12;  // green LED
int runningLED = 11; // white LED
int finishedLED = 10; // red LED// red LED
int startButton = 7; // starts the program (runs "void loop()", push button on the left 
int thirtySecButton = 6; // middle push button (should rename to timerOneButton)
int fortyFiveSecButton = 5; // right push button (should rename to timerTwoButton)

bool isInitializing = false;
bool isInitalized = false;
bool isRunning = false;
bool isFinished = false;

unsigned long startTime;
unsigned long runTime;
unsigned long duration;
int targetDuration;
int counter = 0;
bool setTime = false;

void setup() {
  Serial.begin(9600);
  isInitializing = true;
  Serial.println("Intializing");
  pinMode(initLED, OUTPUT);

  if (isInitializing){
  	digitalWrite(initLED, HIGH);
  }
  else{
  	digitalWrite(initLED, LOW);
  }
  
  pinMode(initCompletedLED, OUTPUT);
  pinMode(runningLED, OUTPUT);
  pinMode(finishedLED, OUTPUT);
  pinMode(startButton, INPUT_PULLUP);
  pinMode(thirtySecButton, INPUT_PULLUP);
  pinMode(fortyFiveSecButton, INPUT_PULLUP);
  
  isInitalized = true;
  
  // continously checks checks whether one of the push buttons is pressed
  // before continuing through void setup(). need while loop because setup() 
  // only runs once
  while (!setTime){
  	if(digitalRead(thirtySecButton) == 0){
  		targetDuration = 30*1000;
    	Serial.println("30");
        setTime = true;
  	}
  	if(digitalRead(fortyFiveSecButton) == 0){
  		targetDuration = 45*1000;
    	Serial.println("45");
      	setTime = true;
  	}
  }
  
  // at the end of setup() (so after timer is set), the robot 
  // has finished intializing 
  if(isInitalized){
    Serial.println("Intialized");
  	digitalWrite(initLED, LOW);
    digitalWrite(initCompletedLED, HIGH);
  }
}
void loop() {
  // continously checks if start button is pressed
  if (digitalRead(startButton) == 0){
    isInitalized = false;
    isRunning = true;
    counter = 1;
    digitalWrite(initCompletedLED, LOW);
    digitalWrite(runningLED, HIGH);
    runTime = millis()-startTime;
  }
  // this condition is only true once, technically could be boolean variable instead
  // makes sure that startTime is not reset to another time once robot runs
   if (counter == 1){
    startTime = millis();
    Serial.println(startTime);
  }
  
  if (isRunning){
  	runRobot();
  }
  else if (isFinished){
  	digitalWrite(runningLED, LOW);
    digitalWrite(finishedLED, HIGH);
  }
  
}
 void runRobot(){
   counter = 0; 
   digitalWrite(runningLED, HIGH);
   delay(5000);
   duration = millis()-startTime;
   Serial.print("duration");
   Serial.println(duration);
   Serial.print("targetDuration");
   Serial.println(targetDuration);
   
   // will stop running runRobot() if time robot has been runing since 
   // started (i.e. duration) is longer than target duratino
   if (duration > (targetDuration)){
   		Serial.println("This works");
   		isRunning = false;   
   		isFinished = true;
  }
    
}
