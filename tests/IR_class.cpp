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
Serial.begin(9600);
 left.setIRStates(true, false);
}
void loop(){
 Serial.println(left.getCurrentState());
  }