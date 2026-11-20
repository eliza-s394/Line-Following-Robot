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
int lineAbsentThres;


void setup() {
  // put your setup code here, to run once:
  pinMode(farLeft, INPUT);
  pinMode(left, INPUT);
  pinMode(middle, INPUT);
  pinMode(right, INPUT);
  pinMode(farRight, INPUT);
  Serial.begin(9600);

  lineAbsentThres = 35;

}

void loop() {
  // put your main code here, to run repeatedly:

  // read values of each IR sensor and assigns it to respective variable
  int valFarLeft = analogRead(farLeft);
  int valLeft = analogRead(left);
  int valMiddle= analogRead(middle);
  int valFarRight = analogRead(farRight);
  int valRight = analogRead(right);
/*
  // use for debugging -> outputs values of IR sensors to Serial Monitor
  Serial.print("farLeft: ");
  Serial.println(analogRead(farLeft));
  Serial.print("left: ");
  Serial.println(analogRead(left));
  Serial.print("middle: ");
  Serial.println(analogRead(middle));
  Serial.print("right: ")
  Serial.println(analogRead(right));
  Serial.print("farRight: ");
  Serial.println(analogRead(farRight));
  Serial.println("newRound");
  delay(4000);

*/
  Serial.println(calculateWeightedAvg(30, 20, 400, 32, 34));
  delay(1000);
}

// calculates weighted average
// parameters = the IR sensor readings = weights
double calculateWeightedAvg(int valFarLeft, int valLeft, int valMiddle, int valRight, int valFarRight){
  Serial.print("threshold: ");
  Serial.println(lineAbsentThres);

  /* 
  Lines: 78-92
  lineAbsentThres = the typical IR reading when the sensor is above a white surface
  Explanation: if the IR sensor detects a white surface, send the IR sensor value to 0 
  Reasoning: if calculateWeightedAvg parameters are (400, 30, 30, 32, 34) would expect a reading of about -2. 
  However when the weights 30, 30, 32, and 34 are considered, the resulting weighted average is about -1.5
  */
  if (valFarLeft < lineAbsentThres){
    valFarLeft = 0;
  }
  if (valLeft < lineAbsentThres){
    valLeft = 0;
  }
  if (valMiddle < lineAbsentThres){
    valMiddle = 0;
  }
  if (valRight < lineAbsentThres){
    valRight = 0;
  }
  if (valFarRight < lineAbsentThres){
    valFarRight = 0;
  }
  Serial.print("valfarLeft: ");
  Serial.println(valFarLeft);
  float sumOfWeights = valFarLeft + valLeft + valMiddle + valRight + valFarRight;
  float numerator = (farLeftPos*valFarLeft) + (leftPos*valLeft) + (middlePos*valMiddle) + (rightPos*valRight) + (farRightPos*valFarRight); 
  Serial.print("numerator: ");
  Serial.println(numerator);
  Serial.print("denominator"); 
  Serial.println(sumOfWeights);

  float weightedAvg = numerator / sumOfWeights;
  return weightedAvg;
}