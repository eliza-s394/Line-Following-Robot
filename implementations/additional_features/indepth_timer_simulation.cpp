/* 
Date Created: 12/15/2026 

Purpose: This program simulates the integration of the push buttons, LEDs, and overall timer
with the robot in Arduino. It takes advantage of the Serial Monitor and delay() function to mimic the different states the
robot goes through. 

Detailed Description: There are 4 push buttons: start, timer1, timer2, and reset. Each push button corresponds to a
different LED (startLED, timer1LED, timer2LED, and defaultLED). When the robot is powered on (i.e. Arduino), the user can 
set a timer for how long the robot will run after the initial detection of the line (toggle between timer1, timer2, and default timer). 
In this iteration, the reset button acts as a third timer by defaulting to a specific time. In addition, after the 
timer ends, the robot stops and the program is essentially over. The robot needs to be restarted and program needs to start 
from the beginning in order to have robot follow the line again.

Future Work: Change the default mode to the robot running continuously until manually stopped or shut off. Instead of 
robot shutting down after timer ends, include the option to run the robot again (e.g. if the start button is pressed a third time)

*/
// assigns push buttons to a pin on the Arduino
int startButton = 6; 
int timerButton1 = 5; 
int timerButton2 = 4; 
int resetButton = 3; 
 
// assigns LED to a pin on the Arduino
int startLED = 9; 
int timer1LED = 8; 
int timer2LED = 7; 
int defaultLED = 10;  

// sets each push button to correspond to a specific time
unsigned long timer1 = 30UL*1000; 
unsigned long timer2 = 45UL*1000; 
unsigned long defaultTimer = 60UL*1000; // if no timer push button is pressed, default timer is used

// variables for push button & timer logic
bool endOfTimer = false; 
bool foundLine = false; 
bool isRunning = false;
bool isStopping = false;
bool isStopped = false;

int numStartPressed = 0; 

unsigned long startTime; 
unsigned long runTime; 
unsigned long targetDuration; 

// variables for buzzer logic
int buzzer = 11;
int note = 440;

// simulates robot moving forward to find line
void findLine(){ 
  Serial.println("Finding line");
  delay(5000);
  Serial.println("Found line");
  foundLine = true; 
  digitalWrite(startLED, HIGH); 
  startTime = millis(); 
} // end of findLine()

// main code
void runRobot(){ 
  Serial.println("Running Robot");
  if (!foundLine){
  findLine();
  }
  delay(200);
  Serial.println("End of runRobot");
}  // end of runRobot()

// checks if timer ended
bool checkIfTimerEnded(){ 
  runTime = millis() - startTime; // calculates overall runtime at the specific instant 
  Serial.println("checkIfTimerEnded");
  if (targetDuration < runTime){ // checks if passed targetDuration (if timer ended)
    return true; 
  }
  return false;
} // end of checkIfTimerEnded()

// simulates slowing the motors to a stop
void stoppingRobot(){
  Serial.println("Stopping Robot");
  isStopping = false;
  isStopped = true;
} // end of stoppingRobot()

// simulates final state for robot (completely stopped & LEDS turned off
void stopRobot(){ 
  Serial.println("Stopped Robot");
  digitalWrite(startLED, LOW); 
  digitalWrite(timer1LED, LOW); 
  digitalWrite(timer2LED, LOW); 
} // end of stopRobot()

void setTimer(){ 
  /* FOR DEBUGGING
  Serial.println(timer1);
  Serial.println(timer2);
  Serial.println(defaultTimer);
  */

  targetDuration = defaultTimer;

  // allows user to change the timer until start button is pressed (i.e. while numStartPressed < 1)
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
     // first time start button is pressed, the start LED turns on for 3 seconds to indicate
     // timer is set and cannot be changed
     else if(digitalRead(startButton) == 0){ 
      digitalWrite(startLED, HIGH); 
      delay(3000); 
      digitalWrite(startLED, LOW);
      numStartPressed += 1;  
     } 
  }  
  Serial.println("exited first while loop in setup");
  Serial.println("numStart Pressed 1");

  // after start button is pressed once,  checks if it is pressed a second time
  // second time start button is pressed, robot is now able to run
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

// initialization, runs once
void setup() { 
  pinMode(startButton, INPUT_PULLUP);
  pinMode(timerButton1, INPUT_PULLUP); 
  pinMode(timerButton2, INPUT_PULLUP);  
  pinMode(resetButton, INPUT_PULLUP); 
  pinMode(startLED, OUTPUT); 
  pinMode(defaultLED, OUTPUT);
  pinMode(timer1LED, OUTPUT); 
  pinMode(timer2LED, OUTPUT);
  pinMode(buzzer, OUTPUT); 
  Serial.begin(9600); 
 
  setTimer(); 
} // end of setup()

// main loop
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
    tone(buzzer, note, 500); // buzzer plays once when robot comes to a complete stop
  }
  else if (isStopped){
    stopRobot(); // keeps robot stopped for the rest of the program 
                // (must restart robot and run program again to have robot follow line again)
  } 

} // end of loop()
