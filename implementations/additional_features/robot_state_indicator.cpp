/* 
* Created by Eliza Sicard on 11/7/2026
* Program lights up different LEDs to reflect the state of the robot (initalizing, 
initalized, running, and finished/completed; only one LED lights up at a time
* Need to edit and clean it up, but logic works

*/

int initLED = 13; // blue LED (lights up when void setup() runs)
int initCompletedLED = 12; // green LED
int runningLED = 11; // white LED
int finishedLED = 10; // red LED
int startButton = 2; // starts the program (runs "void loop()")

bool isInitializing = false;
bool isInitalized = false;
bool isRunning = false;
bool isFinished = false;

void setup()
{
  Serial.begin(9600);
  isInitializing = true;
  Serial.println("Intializing");
  pinMode(initLED, OUTPUT);

  if (isInitializing){
  	digitalWrite(initLED, HIGH); // blue LED lights up when Initializing
  }
  else{
  	digitalWrite(initLED, LOW);
  }
  
  // configures pins
  pinMode(initCompletedLED, OUTPUT);
  pinMode(runningLED, OUTPUT);
  pinMode(finishedLED, OUTPUT);
  pinMode(startButton, INPUT_PULLUP);
  
  isInitalized = true;
  
  if(isInitalized){
    Serial.print("Intialized");
  	digitalWrite(initLED, LOW);
    digitalWrite(initCompletedLED, HIGH); // green LED lights up when initialization is completed
  }
  
}

void loop()
{
  Serial.println("Running");
  // turns white LED on to represent root now in Run state once push button is pressed
  if (digitalRead(startButton) == 0){  // see INPUT_PULLUP Documentation and info about Pull-Up Resistors
    isInitalized = false;
    isRunning = true;
    digitalWrite(initCompletedLED, LOW);
    digitalWrite(runningLED, HIGH);
  }
  
  // main program that controls robot (see runRobot()) runs, if the robot is in the 'run' state
  if (isRunning){
  	runRobot();
  }
  // when runRobot() finsihes, redLED turns on
  else if (isFinished){
  	digitalWrite(runningLED, LOW);
    digitalWrite(finishedLED, HIGH);
  }
 
}

void runRobot(){
  	delay(5000); // placeholder for rest of runRobot() body
  
  	// when main body of runRobot is done, transitioning to Completed state
    isRunning = false;
    isFinished = true;
}

