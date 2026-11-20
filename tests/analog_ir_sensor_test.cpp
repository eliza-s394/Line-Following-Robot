/*
Purpose: reads and outputs the value of each analog IR sensor in the Serial Monitor
Date Created: November 7, 2026
*/

// when wiring, left should be defined from the perspective of the car
int farLeft = A0;
int left = A1;
int middle = A2;
int right = A3;
int farRight = A4;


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
  Serial.print("farLeft: ");
  Serial.println(analogRead(farLeft));
  Serial.print("left: ");
  Serial.println(analogRead(left));
  Serial.print("middle: ");
  Serial.println(analogRead(middle));
  Serial.print("right: ");
  Serial.println(analogRead(right));
  Serial.print("farRight: ");
  Serial.println(analogRead(farRight));
  Serial.println("newRound");
  delay(4000);


 

}
