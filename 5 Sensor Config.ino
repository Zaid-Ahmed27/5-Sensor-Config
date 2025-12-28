
#include <Servo.h>

Servo myservo;
#define IR_SENSOR_khee 49
#define IR_SENSOR_RIGHT 48
#define IR_SENSOR_mid 47
#define IR_SENSOR_LEFT 46
#define IR_SENSOR_ghas 45

#define MOTOR_SPEED 150
#define Half MOTOR_SPEED/2
#define leftechoPin 22
#define lefttrigPin 23

#define rightechoPin 24
#define righttrigPin 25

#define frontechoPin 26
#define fronttrigPin 27

#define ENA  2
#define R1  3 
#define R2  4
#define ENB  5
#define L3  6
#define L4  7

int Speed = 150 ;
int slow = 100;

int check =0;
int rightdistance, leftdistance, frontdistance, rfrontdistance =0;

void setup()
{
  Serial.begin(9600);
  //The problem with TT gear motors is that, at very low pwm value it does not even rotate.
  //If we increase the PWM value then it rotates faster and our robot is not controlled in that speed and goes out of line.
  //For that we need to increase the frequency of analogWrite.
  //Below line is important to change the frequency of PWM signal on pin D5 and D6
  //Because of this, motor runs in controlled manner (lower speed) at high PWM value.
  //This sets frequecny as 7812.5 hz.
  TCCR0B = TCCR0B & B11111000 | B00000010 ;
  
  // put your setup code here, to run once:
  pinMode(ENA, OUTPUT);
  pinMode(R1, OUTPUT);
  pinMode(R2, OUTPUT);
  pinMode(ENB, OUTPUT);
  pinMode(L3, OUTPUT);
  pinMode(L4, OUTPUT);

  pinMode(IR_SENSOR_RIGHT, INPUT);
  pinMode(IR_SENSOR_khee, INPUT);
  pinMode(IR_SENSOR_LEFT, INPUT);
  pinMode(IR_SENSOR_ghas, INPUT);
  pinMode(IR_SENSOR_mid, INPUT);  

  pinMode(righttrigPin, OUTPUT); //
  pinMode(rightechoPin, INPUT);
  
  pinMode(fronttrigPin, OUTPUT); //
  pinMode(frontechoPin, INPUT);
  pinMode(lefttrigPin, OUTPUT); //
  pinMode(leftechoPin, INPUT);
   
   myservo.attach(8);
  myservo.write(180);
  delay(200);
  Stop();   
  

}
int count =0;

void loop()
{
  
  int rightIRSensorValue = !digitalRead(IR_SENSOR_RIGHT);
  int kheeIRSensorValue = !digitalRead(IR_SENSOR_khee);
  int ghasIRSensorValue = !digitalRead(IR_SENSOR_ghas);
  int leftIRSensorValue = !digitalRead(IR_SENSOR_LEFT);
  int midIRSensorValue = !digitalRead(IR_SENSOR_mid);
  Serial.print(ghasIRSensorValue);
  Serial.print('\t');
  Serial.print(leftIRSensorValue);
  Serial.print('\t');
  Serial.print(midIRSensorValue);
  Serial.print('\t');
  Serial.print(rightIRSensorValue);
  Serial.print('\t');
  Serial.print(kheeIRSensorValue);
  Serial.println('\t');
  checkfrontsensor();
  checkrightsensor();
  checkleftsensor();
  //checkrfrontsensor();
  
  Serial.print(leftdistance);
  Serial.print('\t');
  Serial.print(frontdistance);
  Serial.print('\t');
  Serial.println(rightdistance);
if(leftdistance<15 && count ==0)
 {
  Stop();
  delay (100);
  Forward();
  delay(200);
  myservo.write(90);
  delay(5000);
   myservo.write(180);
   delay(200);
   count++;
 }
  else
  {
   
if(ghasIRSensorValue == HIGH && leftIRSensorValue == HIGH && midIRSensorValue == LOW  && kheeIRSensorValue == HIGH )
{
  Forward();
  }
  if(ghasIRSensorValue == HIGH && leftIRSensorValue == HIGH && midIRSensorValue == HIGH  && kheeIRSensorValue == HIGH )
{
  Rightl();
  delay(500);
  }
  else if(ghasIRSensorValue == LOW && leftIRSensorValue == LOW && midIRSensorValue == LOW  && kheeIRSensorValue == LOW )
{
  Forward();
  }
  else if(ghasIRSensorValue == HIGH && leftIRSensorValue == LOW && midIRSensorValue == LOW  && kheeIRSensorValue == HIGH )
{
  Forward();
  }
  else if(ghasIRSensorValue == HIGH && leftIRSensorValue == HIGH && midIRSensorValue == HIGH  && kheeIRSensorValue == LOW )
{
  Right();
  }
  else if(ghasIRSensorValue == HIGH && leftIRSensorValue == HIGH && midIRSensorValue == HIGH  && kheeIRSensorValue == LOW )
{
  Right();
  }
  else if(ghasIRSensorValue == HIGH && leftIRSensorValue == HIGH && midIRSensorValue == LOW  && kheeIRSensorValue == LOW )
{
  Right();
  }
  else if(ghasIRSensorValue == HIGH && leftIRSensorValue == LOW && midIRSensorValue == LOW  && kheeIRSensorValue == LOW )
{
  Right();
  }
  else if(ghasIRSensorValue == LOW && leftIRSensorValue == HIGH && midIRSensorValue == HIGH  && kheeIRSensorValue == HIGH )
{
 Left();
  }
  else if(ghasIRSensorValue == LOW && leftIRSensorValue == LOW && midIRSensorValue == HIGH  && kheeIRSensorValue == HIGH )
{
 Left();
  }
  else if(ghasIRSensorValue == LOW && leftIRSensorValue == LOW && midIRSensorValue == LOW  && kheeIRSensorValue == HIGH )
{
 Left();
  }
  else if(ghasIRSensorValue == LOW && leftIRSensorValue == LOW && midIRSensorValue == LOW  && kheeIRSensorValue == HIGH )
{
 Left();
  }
  /*
else if(ghasIRSensorValue == HIGH && leftIRSensorValue == HIGH  && midIRSensorValue == LOW && rightIRSensorValue == LOW && kheeIRSensorValue == HIGH)
 {
  Right();
  }
  else if(ghasIRSensorValue == HIGH && leftIRSensorValue == HIGH  && midIRSensorValue == LOW && rightIRSensorValue == LOW && kheeIRSensorValue == LOW)
 {
  Right();
  }
else if(ghasIRSensorValue == HIGH && leftIRSensorValue == LOW && midIRSensorValue == LOW && rightIRSensorValue == LOW && kheeIRSensorValue == LOW)
 {
  Right();
  }
  else if(ghasIRSensorValue == HIGH && leftIRSensorValue == HIGH && midIRSensorValue == HIGH && rightIRSensorValue == LOW && kheeIRSensorValue == LOW)
 {
  Forward();
  }
   else if(ghasIRSensorValue == LOW && leftIRSensorValue == LOW && midIRSensorValue == LOW && rightIRSensorValue == LOW && kheeIRSensorValue == HIGH)
 {
  Right();
  }
  else if(ghasIRSensorValue == LOW && leftIRSensorValue == LOW && midIRSensorValue == LOW && rightIRSensorValue == LOW && kheeIRSensorValue == LOW)
 {
  Right();
  }
    else if(ghasIRSensorValue == HIGH && leftIRSensorValue == HIGH && midIRSensorValue == HIGH && rightIRSensorValue == HIGH && kheeIRSensorValue == HIGH)
 {
  Left();
  }
    //LEFT
else if(ghasIRSensorValue == HIGH && leftIRSensorValue == LOW  && midIRSensorValue == LOW && rightIRSensorValue == HIGH && kheeIRSensorValue == HIGH)
 {
  Left();
  }
  else if(ghasIRSensorValue == LOW && leftIRSensorValue == LOW  && midIRSensorValue == LOW && rightIRSensorValue == HIGH && kheeIRSensorValue == HIGH)
 {
  Left();
  }
else if(ghasIRSensorValue == LOW && leftIRSensorValue == HIGH && midIRSensorValue == HIGH && rightIRSensorValue == HIGH && kheeIRSensorValue == HIGH)
 {
  Left();
  }
  */
 else 
 {
  Stop();
  }
  }
}

void Forward()
{
  analogWrite(ENA,Speed);
  digitalWrite(R1, HIGH);
  digitalWrite(R2, LOW);
  digitalWrite(L3, HIGH);
  digitalWrite(L4, LOW);
  analogWrite(ENB,Speed);
  Serial.println("Forward");
  }
  void Backward()
{
  analogWrite(ENA,Speed);
  digitalWrite(R1, LOW);
  digitalWrite(R2, HIGH);
  digitalWrite(L3, LOW);
  digitalWrite(L4, HIGH);
  analogWrite(ENB,slow);
  Serial.println("back");
  }
  void Left()
  {
  analogWrite(ENA,Speed);
  digitalWrite(R1, HIGH);
  digitalWrite(R2, LOW);
  digitalWrite(L3, LOW);
  digitalWrite(L4, HIGH);
  analogWrite(ENB,slow);
  Serial.println("left");
    }
  void Right()
  {
  analogWrite(ENA,slow);
  digitalWrite(R1, LOW);
  digitalWrite(R2, HIGH);
  digitalWrite(L3, HIGH);
  digitalWrite(L4, LOW);
  analogWrite(ENB,Speed);
  Serial.println("right");
    }
    void Rightl()
  {
  analogWrite(ENA,Speed);
  digitalWrite(R1, LOW);
  digitalWrite(R2, HIGH);
  digitalWrite(L3, HIGH);
  digitalWrite(L4, LOW);
  analogWrite(ENB,Speed);
  Serial.println("right");
    }
  void Stop()
  {
  digitalWrite(ENA, 0);
  digitalWrite(R1, LOW);
  digitalWrite(R2, LOW);
  digitalWrite(L3, LOW);
  digitalWrite(L4, LOW);
  digitalWrite(ENB, 0);
  Serial.println("Stop");
  }

void checkfrontsensor(){
  digitalWrite(fronttrigPin, LOW);
  delayMicroseconds(2);
  // Sets the trigPin HIGH (ACTIVE) for 10 microseconds
  digitalWrite(fronttrigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(fronttrigPin, LOW);
  // Reads the echoPin, returns the sound wave travel time in microseconds
  int frontduration = pulseIn(frontechoPin, HIGH);
  // Calculating the distance
  frontdistance = frontduration * 0.034 / 2; // Speed of sound wave divided by 2 (go and back)
  // Displays the distance on the Serial Monitor

  }
 void checkrightsensor(){
  digitalWrite(righttrigPin, LOW);
  delayMicroseconds(2);
  // Sets the trigPin HIGH (ACTIVE) for 10 microseconds
  digitalWrite(righttrigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(righttrigPin, LOW);
  // Reads the echoPin, returns the sound wave travel time in microseconds
  int rightduration = pulseIn(rightechoPin, HIGH);
  // Calculating the distance
  rightdistance = rightduration * 0.034 / 2; // Speed of sound wave divided by 2 (go and back)
  // Displays the distance on the Serial Monitor

  }
 void checkleftsensor(){
  digitalWrite(lefttrigPin, LOW);
  delayMicroseconds(2);
  // Sets the trigPin HIGH (ACTIVE) for 10 microseconds
  digitalWrite(lefttrigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(lefttrigPin, LOW);
  // Reads the echoPin, returns the sound wave travel time in microseconds
  int leftduration = pulseIn(leftechoPin, HIGH);
  // Calculating the distance
  leftdistance = leftduration * 0.034 / 2; // Speed of sound wave divided by 2 (go and back)
  // Displays the distance on the Serial Monitor

  }
