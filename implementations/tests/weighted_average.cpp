/*
Purpose: calculate the weighted average to determine where the line is (which IR sensor does or does not
see the line); takes the IR sensors as the weights

Date Updated: December 15, 2026
Update reflects use of only 3 IR sensors.
*/

// assigns IR sensor to a pin on the Arduino
//int farLeft = A0;
int left = A1;
int middle = A2;
int right = A3;
//int farRight = A4;

//  assigns a position value to each IR sensor
//int farLeftPos = -2;
int leftPos = -30;
int middlePos = 0;
int rightPos = 30;
//int farRightPos = 2;
int lineAbsentThres;
int lineAbsentBase;

double calculateWeightedAvg(int valLeft, int valMiddle, int valRight){
  // parameters = the IR sensor readings = weights
  float sumOfWeights = valLeft + valMiddle + valRight;
  float numerator = (leftPos*valLeft) + (middlePos*valMiddle) + (rightPos*valRight); 
  float weightedAvg = numerator / sumOfWeights;
  return weightedAvg;
}
void setup() {
  // put your setup code here, to run once:
  pinMode(farLeft, INPUT);
  pinMode(left, INPUT);
  pinMode(middle, INPUT);
  pinMode(right, INPUT);
  pinMode(farRight, INPUT);
  Serial.begin(9600);

  lineAbsentThres = 35;
  lineAbsentBase = 120;

}

void loop() {
  // put your main code here, to run repeatedly:
  
  // read values of each IR sensor
 // int valFarLeft = analogRead(farLeft);
  int valLeft = analogRead(left);
  int valMiddle= analogRead(middle);
 //int valFarRight = analogRead(farRight);
  int valRight = analogRead(right);
/*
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

*/
  Serial.println(calculateWeightedAvg(119-lineAbsentBase, 119-lineAbsentBase, 600-lineAbsentBase)); // outputs -1.01
  //Serial.println(calculateWeightedAvg(32, 400, 20, 35,30)); // outputs -0.71

  delay(1000);
}



