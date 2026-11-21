/*
Purpose: calculate the weighted average to determine where the line is (which IR sensor does or does not
see the line); takes the IR sensors as the weights

Thought Process: added new method check() that sends an IR sensor reading to 0 if it is below the base threshold (lineAbsentBase) for a
white surface; changed position values to reflect the PWM/speed error (experimentally determined the speed error)
Date Updated: November 21, 2026
*/

// assigns IR sensor to a pin on the Arduino
int farLeft = A0;
int left = A1;
int middle = A2;
int right = A3;
int farRight = A4;

// assigns a position value to each IR sensor
// position values determined experimentally -> "directly" connected to the PWM error of the motors
int farLeftPos = -60;
int leftPos = -30;
int middlePos = 0;
int rightPos = 30;
int farRightPos = 60;
int lineAbsentBase;


void setup() {
  // put your setup code here, to run once:
  pinMode(farLeft, INPUT);
  pinMode(left, INPUT);
  pinMode(middle, INPUT);
  pinMode(right, INPUT);
  pinMode(farRight, INPUT);
  Serial.begin(9600);
  lineAbsentBase = 35;

  
}
void loop() {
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
  
  // simulates analog readings from IR sensors
  valFarLeft = 400;
  valLeft = 400;
  valMiddle = 30; 
  valRight = 38;
  valFarRight = 34;
  
  // checks valid IR sensor readings; if below base threshold over white surface, 
  // sends reading to 0 as to avoid negative weights in weighted calculation
  int newValFarLeft = check(valFarLeft, lineAbsentBase);
  int newValLeft = check(valLeft, lineAbsentBase);
  int newValMiddle = check(valMiddle, lineAbsentBase);
  int newValRight = check(valRight, lineAbsentBase);
  int newValFarRight = check(valFarRight, lineAbsentBase);
  
  double weightedAvg;
  double errorPWM;
  weightedAvg = calculateWeightedAvg(newValFarLeft-lineAbsentBase, newValLeft-lineAbsentBase, newValMiddle-lineAbsentBase, newValRight-lineAbsentBase, newValFarRight-lineAbsentBase);
  errorPWM = weightedAvg;	
  Serial.println(weightedAvg);
  
}

double calculateWeightedAvg(int valFarLeft, int valLeft, int valMiddle, int valRight, int valFarRight){
  // parameters = the IR sensor readings = weights
  double sumOfWeights = valFarLeft + valLeft + valMiddle + valRight + valFarRight;
  double val1 = farLeftPos*valFarLeft;
  double val2 = leftPos*valLeft;
  double val3 = middlePos*valMiddle;
  double val4 = rightPos*valRight;
  double val5 = farRightPos*valFarRight;
  double numerator = val1 + val2 + val3 + val4 + val5;
  double weightedAvg = numerator / sumOfWeights;
  return weightedAvg;
}

// checks if IR sensor is below the base threshold
double check(int val, int base){
  if (val < base){
  	return base;
  }
  return val;
}