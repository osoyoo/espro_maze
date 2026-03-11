
/*  ___   ___  ___  _   _  ___   ___   ____ ___  ____  
 * / _ \ /___)/ _ \| | | |/ _ \ / _ \ / ___) _ \|    \ 
 *| |_| |___ | |_| | |_| | |_| | |_| ( (__| |_| | | | |
 * \___/(___/ \___/ \__  |\___/ \___(_)____)___/|_|_|_|
 *                  (____/ 
 * Osoyoo Wifi Arduino Robot Car project
 * OSOYOO Espro MazeSolving Project
 * tutorial url: https://osoyoo.com/?p=61269
 */

/*From 6 IR tracking sensors */
#define LeftSensor1 33  //Far Left Sensor
#define LeftSensor2 35  //Left Sensor
#define CenterSensor 34 //Center Sensor
#define RightSensor2 39 //Right Sensor
#define RightSensor1 36 //Far Right Sensor
#define FrontSensor 15  // front sensor ahead of Center Sensor

#define FAST_SPEED 90
#define MV_SPEED 70
#define MIN_TURN_SPEED  90     //back speed
//Define LeftSensor298N Dual H-Bridge Motor Controller Pins
#define speedPinR 16    //  RIGHT PWM pin connect MODEL-X ENA
#define RightMotorDirPin1  23    //Right Motor direction pin 1 to MODEL-X IN1 
#define RightMotorDirPin2  25    //Right Motor direction pin 2 to MODEL-X IN2
#define speedPinL 17    // Left PWM pin connect MODEL-X ENB
#define LeftMotorDirPin1  26    //Left Motor direction pin 1 to MODEL-X IN3 
#define LeftMotorDirPin2  27   //Left Motor direction pin 1 to MODEL-X IN4 


#define movetime  300   //time to move forward
#define turntime  300   //time to turn left
#define leftturntime  700   //time to turn left
#define rightturntime  500   //time to turn left
#define Uturntime  1000   //time to turn left
#define stoptime  50   //time to check next status
#define breaktime  20   //time to move backward

void  Left(int L_SPEED=MV_SPEED)  //left motor
{
  if (L_SPEED<0){
    digitalWrite(LeftMotorDirPin1,HIGH);
    digitalWrite(LeftMotorDirPin2,LOW);
    analogWrite(speedPinL,-L_SPEED);
  } else {
    digitalWrite(LeftMotorDirPin1,LOW);
    digitalWrite(LeftMotorDirPin2,HIGH);   
    analogWrite(speedPinL,L_SPEED);
  }
  
}
void Right(int R_SPEED=MV_SPEED)  //right motor
{
    if (R_SPEED<0){
      digitalWrite(RightMotorDirPin1, HIGH);
      digitalWrite(RightMotorDirPin2,LOW);
       analogWrite(speedPinR,-R_SPEED);
    }
    else {
      digitalWrite(RightMotorDirPin1, LOW);
      digitalWrite(RightMotorDirPin2, HIGH);     
       analogWrite(speedPinR,R_SPEED);
    }
 
}
void move(int L_speed=MV_SPEED,int R_speed=MV_SPEED)  //Forward
{
  Left(L_speed);
  Right(R_speed);
}
void stopcar()    //Stop
{
  digitalWrite(RightMotorDirPin1, LOW);
  digitalWrite(RightMotorDirPin2,LOW);
  digitalWrite(LeftMotorDirPin1,LOW);
  digitalWrite(LeftMotorDirPin2,LOW);
  analogWrite(speedPinL,0);
  analogWrite(speedPinR,0);
}
void setup() {
  pinMode(RightMotorDirPin1, OUTPUT); 
  pinMode(RightMotorDirPin2, OUTPUT); 
  pinMode(speedPinL, OUTPUT);  
  pinMode(LeftMotorDirPin1, OUTPUT);
  pinMode(LeftMotorDirPin2, OUTPUT); 
  pinMode(speedPinR, OUTPUT); 
  pinMode(LeftSensor1,INPUT);
  pinMode(LeftSensor2,INPUT);
  pinMode(FrontSensor,INPUT);
  pinMode(RightSensor1,INPUT);
  pinMode(RightSensor2,INPUT);
  pinMode(CenterSensor,INPUT);
  stopcar();//stop move  
  Serial.begin(115200);
 // turnLeft();
 // stopcar();//stop move  
   /*
  Left(MIN_TURN_SPEED);
  delay(leftturntime);
  stopcar();
  Left(-MIN_TURN_SPEED);
  delay(leftturntime);
  stopcar();
  delay(1000);
  Right(MIN_TURN_SPEED);
  delay(rightturntime);
  Right(-MIN_TURN_SPEED);
  delay(rightturntime);
  stopcar();
 delay(1000);

  move(MIN_TURN_SPEED,-MIN_TURN_SPEED);
  delay(Uturntime);
  stopcar();
  delay(2000);
  */
}
int L1() {
  return !digitalRead(LeftSensor1);
}
int L2() {
  return !digitalRead(LeftSensor2);
}
int C0() {
  return !digitalRead(CenterSensor);
}
int R1(){
  return !digitalRead(RightSensor1);
}
int R2(){
  return !digitalRead(RightSensor2);
}
int F0(){
  return digitalRead(FrontSensor);
}

void loop() {
  // SENSOR POSITION
  //                       F0(D2)
  //L1(A0)   L2(A1)        C0(A2)           R2(A3)       R1(D13)
  //
solveMaze();
}
void solveMaze() {
  int sFarLeft = L1(); 
  int sLeft    = L2();   
  int sCenter  = C0();
  int sRight   = R2();
  int sFarRight= R1(); 
  int sFront   = F0(); 

  // 1) Priority: T-intersection Left
  if (sFarLeft == 1 && sLeft == 1) {
    move(MV_SPEED, MV_SPEED);
    delay(100); 
    turnLeft();
  }
  // 2) Priority: Straight Path / Normal Tracking
  else if (sFront == 1 ) {
    LineTracking();
  }
  // 3) Priority: Right turn only
  else if (sFarRight == 1 && sRight == 1) {
    move(MV_SPEED, MV_SPEED); 
    delay(100);
    turnRight();
  }
  // 4) NEW: Recovery Logic - If stuck on the far edges (Over-turned)
  else if (sFarLeft == 1 && sCenter == 0) {
    move(-MIN_TURN_SPEED, MIN_TURN_SPEED); // Sharp left to find center
  }
  else if (sFarRight == 1 && sCenter == 0) {
    move(MIN_TURN_SPEED, -MIN_TURN_SPEED); // Sharp right to find center
  }
  else if (sRight == 1 || sCenter == 1 || sLeft==1) {
    LineTracking(); // Sharp right to find center
    delay(stoptime);
    stopcar();
    delay(stoptime);
  }
  // 5) Priority: Dead End
  else if (sLeft == 0 && sRight == 0 &&  sFarLeft == 0 && sFarRight == 0 && sCenter == 0) {
    turnU();
  }
  LineTracking();
}

// --- Refined Turning Functions ---
void turnLeft() {
  move(-MIN_TURN_SPEED, MIN_TURN_SPEED);
  // Rotate until the center sensor JUST touches the line
  while(C0() == 0 && F0() == 0); 
  
  // BRAKE: Instead of just stopping, briefly reverse motors to kill momentum
  move(MIN_TURN_SPEED, -MIN_TURN_SPEED); 
  delay(breaktime); 
  
  stopcar(); 
  delay(stoptime); 
}

void turnRight() {
  move(MIN_TURN_SPEED, -MIN_TURN_SPEED); 
  while(C0() == 0 && F0() == 0);
  
  // BRAKE: Brief reverse to stop momentum
  move(-MIN_TURN_SPEED, MIN_TURN_SPEED);
  delay(breaktime);
  
  stopcar(); 
  delay(stoptime); 
}
void turnU() {
  move(MIN_TURN_SPEED, -MIN_TURN_SPEED);
  while(C0() == 0 && F0() == 0  && L2() == 0  && R2() == 0) {
    // Keep turning until the line is found again
  }
  move(-MIN_TURN_SPEED, MIN_TURN_SPEED);
  delay(breaktime);
  stopcar(); 
  delay(stoptime); 
}
void LineTracking(){
  int s1 = L1();   // Far Left
  int s2 = L2();   // Left
  int s3 = C0();   // Center
  int s4 = R2();  // Right
  int s5 = R1();  // Far Right
  int count=s1+s2+s3+s4+s5;
  
  Serial.print(s1);
  Serial.print(s2);
  Serial.print(s3);
  Serial.print(s4);
  Serial.print(s5);
  Serial.println(F0());
 
  float sensors;
  if (count==0) sensors=999;
  else
  sensors=(s1*10.0+s2*5.0-s4*5.0-s5*10.0)/count;
  if (sensors >900) {
    // All sensors on white: No line detected, continue forward slowly
    move(MV_SPEED, MV_SPEED);
 
  }
  else if (abs(sensors)<2  ) {
    // Center sensors on black line: Go straight
    // All sensors on white: No line detected, continue forward slowly
    move(MV_SPEED, MV_SPEED);
 
  }
  else if (sensors>=2 && sensors <5 ) {
    // Left and center on black: Line is on left, turn LEFT
    move(MV_SPEED, FAST_SPEED);
 
  }
  else if (sensors >=5 && sensors<7.5) {
    // Left sensors on black: Line is more to left, turn LEFT stronger
    move(MV_SPEED, FAST_SPEED);
 
  }
  else if (sensors >=7.5) {
    // Far left sensors on black: Line is far left, sharp LEFT turn
    move(-MV_SPEED, FAST_SPEED);
  
  }
  else if (sensors<= -2 && sensors>-5) {
    // Center and right on black: Line is on right, turn RIGHT
    move(FAST_SPEED,MV_SPEED);
  
  }
  else if (sensors <=-5 && sensors>-7.5) {
    // Right sensors on black: Line is more to right, turn RIGHT stronger
    move(FAST_SPEED,MV_SPEED);
 
  }
  else if (sensors<=-7.5) {
    // Far right sensors on black: Line is far right, sharp RIGHT turn
    move(FAST_SPEED,-MV_SPEED);
    
  }
}