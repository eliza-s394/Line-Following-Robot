/*
Purpose: calculate the weighted average to determine where the line is (which IR sensor does or does not
see the line); takes the IR sensors as the weights 
Date Created: November 15, 2026
*/

// assigns IR sensor to a pin on the Arduino
int farLeft = A0;
int left = A1;
int middle = A2;
int right = A3;
int farRight = A4;

//  assigns a position value to each IR sensor
int farLeftPos = -2;
int leftPos = -1;
int middlePos = 0;
int rightPos = 1;
int farRightPos = 2;
int lineAbsentBase;


void setup() {
  // put your setup code here, to run once:
  pinMode(farLeft, INPUT);
  pinMode(left, INPUT);
  pinMode(middle, INPUT);
  pinMode(right, INPUT);
  pinMode(farRight, INPUT);
  Serial.begin(9600);

  lineAbsentBase = 30;

}

void loop() {
  // put your main code here, to run repeatedly:

  // read values of each IR sensor
  int valFarLeft = analogRead(farLeft);
  int valLeft = analogRead(left);
  int valMiddle= analogRead(middle);
  int valFarRight = analogRead(farRight);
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
  Serial.println(calculateWeightedAvg(32-lineAbsentBase, 400-lineAbsentBase, 20-lineAbsentBase, 35-lineAbsentBase, 30-lineAbsentBase)); // outputs -1.01
  //Serial.println(calculateWeightedAvg(32, 400, 20, 35,30)); // outputs -0.71

  delay(1000);
}

double calculateWeightedAvg(int valFarLeft, int valLeft, int valMiddle, int valRight, int valFarRight){
  // parameters = the IR sensor readings = weights
  float sumOfWeights = valFarLeft + valLeft + valMiddle + valRight + valFarRight;
  float numerator = (farLeftPos*valFarLeft) + (leftPos*valLeft) + (middlePos*valMiddle) + (rightPos*valRight) + (farRightPos*valFarRight); 
  float weightedAvg = numerator / sumOfWeights;
  return weightedAvg;
}