/*
Purpose: reads and outputs the value of each IR sensor on a
TCRT5000 5 Channel Sensor Module in the Serial Monitor
Date Created: November 1, 2026
*/

// when wiring, left should be defined from the perspective of the car (i.e. if you were 
// sitting in the driver's seat)
int farLeft = 7;
int left = 6;
int middle = 5;
int right = 4;
int farRight = 3;


void setup() {
  // put your setup code here, to run once:
  pinMode(farLeft, INPUT);
  pinMode(left, INPUT);
  pinMode(middle, INPUT);
  pinMode(right, INPUT);
  pinMode(farRight, INPUT);
  Serial.begin(9600);

}

void loop() {
  // put your main code here, to run repeatedly:

  // when IR sensor is over the black line, the expected output is a 0 (LOW)
  Serial.print(digitalRead(farLeft));
  Serial.print(digitalRead(left));
  Serial.print(digitalRead(middle));
  Serial.println(digitalRead(right));
  Serial.println(digitalRead(farRight)); // notice println on last one


 

}
