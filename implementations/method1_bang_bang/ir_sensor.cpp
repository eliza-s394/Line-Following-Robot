/*
Purpose: uses TCRT5000 5 Channel digital IR sensors to program robot to follow a straight and curved line
Date Created: November 20, 2026

Description: creates an IR sensor object with two properties: currentState and pastState; includes getters and setters

The Approach: wanted to detect whether there is a change in the IR sensor reading compared to the last time the IR sensor was read; created a class to avoid
having to create 10 different variables (5 IR sensors each with two states); decided to switch to detecting a change in state rather than just reading 
the value of the IR sensor in order to prevent the speed increment/decrement value from accumulating
*/
class IRSensor{
  private: 
    bool currentState;
    bool pastState;

  public: 
    IRSensor(bool current, bool past){
       currentState = current;
       pastState = past;
     }
     // setters
     void setIRStates(bool newCurrent, bool newPast){
      currentState = newCurrent;
      pastState = newPast;
     }
     // getters
     int getCurrentState(){
      return currentState;
     }
     int getPastState(){
      return pastState;
     }
};

IRSensor left(true, true);


void setup(){
// tests whether class works 
Serial.begin(9600);
 left.setIRStates(true, false);
}
void loop(){
 Serial.println(left.getCurrentState()); 
  }