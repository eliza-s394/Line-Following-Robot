#include <Adafruit_MotorShield.h>
Adafruit_MotorShield AFMS = Adafruit_MotorShield();
Adafruit_DCMotor *rightMotor = AFMS.getMotor(3);
Adafruit_DCMotor *leftMotor = AFMS.getMotor(4);


int left = 4;
int middle = 3;
int right = 2;


int baseSpeed = 100;
int lowSpeed = 10;

bool valLeft;
bool valMiddle;
bool valRight;

  bool newValLeft;
 
  bool newValRight;



void setup() {
  Serial.begin(9600);
  
  Serial.println("Adafruit Motorshield v2 - DC Motor test!");

  if (!AFMS.begin()) 
  {         // create with the default frequency 1.6KHz
   // if (!AFMS.begin(1000)) {  // OR with a different frequency, say 1KHz
    Serial.println("Could not find Motor Shield. Check wiring.");
    while (1);
  }
  Serial.println("Motor Shield found.");


 
 
  pinMode(left, INPUT);
  pinMode(middle, INPUT);
  pinMode(right, INPUT);
  
  Serial.println("hello");


  
 
  rightMotor->setSpeed(baseSpeed);
  leftMotor->setSpeed(baseSpeed);
  rightMotor->run(RELEASE);
  leftMotor->run(RELEASE);
  rightMotor->run(FORWARD);
  leftMotor->run(FORWARD);
}


void loop() {

bool valLeft = digitalRead(left);
bool valMiddle = digitalRead(middle);
bool valRight = digitalRead(right);
  


  rightMotor->run(FORWARD);
  leftMotor->run(FORWARD);


  

  
  if(valMiddle == HIGH)
  {
   newValRight = valRight;
   newValLeft = valLeft;
  }
  else if(valRight == HIGH && newValLeft == LOW)
  {
   newValRight = HIGH;
   newValLeft = LOW;
  }
  else if(valLeft == HIGH && newValRight == LOW)
  {
   newValRight = LOW;
   newValLeft = HIGH;
  }

  if(valMiddle == HIGH)
  {
   rightMotor->setSpeed(baseSpeed);
   leftMotor->setSpeed(baseSpeed);
  }
  else if(newValRight == HIGH)
  {
    rightMotor->setSpeed(lowSpeed);
    leftMotor->setSpeed(baseSpeed);
  }
  else if(newValLeft == HIGH)
  {
   rightMotor->setSpeed(baseSpeed);
   leftMotor->setSpeed(lowSpeed); 
  }


  Serial.print("realright");
  Serial.println(valRight);
  Serial.print("realleft");
  Serial.println(valLeft);
  Serial.print("right");
  Serial.println(newValRight);
  Serial.print("middle");
  Serial.println(valMiddle);
  Serial.print("left");
  Serial.println(newValLeft);
  Serial.println("------------------------------"); 
  
delay(1000);
  
}
