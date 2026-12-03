// far left = binary 000
int left = A3;
int middle = A2;
int right = A1;
// far right = binary 001
int analog_mux = A0;

int mux_s0 = 10;
int mux_s1 = 9;
int mux_s2 = 8;

void setup() {
  // put your setup code here, to run once:
  pinMode(left, INPUT);
  pinMode(middle, INPUT);
  pinMode(right, INPUT);
  pinMode (analog_mux, INPUT);

  pinMode(mux_s0, OUTPUT);
  pinMode(mux_s1, OUTPUT);
  pinMode(mux_s2, OUTPUT);

  Serial.begin(9600);

}

void loop() {
  // put your main code here, to run repeatedly:

  // read farLeft IR sensor (binary 000)
  digitalWrite(mux_s0,LOW );
  digitalWrite(mux_s1, LOW);
  digitalWrite(mux_s2, LOW);

  // read farRight IR sensor (binary 001);
  //digitalWrite(mux_s1, HIGH);


 // Serial.println(analogRead(A0));
  Serial.println("new round");
  Serial.print("farLeft: ");
  Serial.println(analogRead(analog_mux));
  Serial.print("left: ");
  Serial.println(analogRead(left));
  Serial.print("middle: ");
  Serial.println(analogRead(middle));
  Serial.print("right: ");
  Serial.println(analogRead(right));
  digitalWrite(mux_s1, HIGH);
  Serial.print("farRight: ");
  Serial.println(analogRead(analog_mux));
  delay(200);
  

  


}



