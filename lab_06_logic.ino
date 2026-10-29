/*
  ELEC1100 Your Lab#06 & Project Template

  To program the car tracking the white line on a dark mat

  Group No. (number of your project box): 94
  Group Member 1 (name & SID): JAI, Joel James 21375587
  Group Member 2 (name & SID):
  
  testing changes, testing round 2, testing round 3 for vscode pulling from this repo,
  testing round 4 for the new testing branch, testing round 5B2,
  testing round 6 for failed testing round 5B2
  testing round 7 for locking in pull req...

*/

// assign meaningful names to those pins that will be used

const int pinL_Sensor = A5;      //pin A5: left sensor //thi  s sensor is on the left side of the arduino
const int pinB_Sensor = A4;      //pin A4: bumper sensor
const int pinR_Sensor = A3;      //pin A3: right sensor //this sensor is on the right side of the arduino

const int pinL_PWM = 9;          //pin D9: left motor speed //the left motor is on the left side of the hbridge
const int pinL_DIR = 10;         //pin D10: left motor direction

const int pinR_PWM = 11;         //pin D11: right motor speed //the right motor is on the right side of the hbridge
const int pinR_DIR = 12;         //pin D12: right motor direction

//define variables to be used in script

int bumperSensor = 1;  // not sensing white
int leftSensor = 1;    // not sensing white
int rightSensor = 1;   // not sensing white

int countBumper = 0;   // bumper sensor not triggered yet

// the setup function runs once when you press reset or power the board

void setup ()
{
  // define pins as input and output
  pinMode(pinB_Sensor, INPUT);
  pinMode(pinL_Sensor, INPUT);
  pinMode(pinR_Sensor, INPUT);
  
  pinMode(pinL_DIR, OUTPUT);
  pinMode(pinR_DIR, OUTPUT);
  
  pinMode(pinL_PWM, OUTPUT);
  pinMode(pinR_PWM, OUTPUT);
  
  // initialize output pins
  digitalWrite(pinL_DIR, HIGH);   //forward direction    
  digitalWrite(pinR_DIR, HIGH);   //forward direction
  analogWrite(pinL_PWM, 0);       //stop at the start position 
  analogWrite(pinR_PWM, 0);       //stop at the start position 
}

// the loop function runs over and over again forever

void loop() {

  // Arduino is reading the sensor measurements
  bumperSensor = digitalRead(pinB_Sensor);
  leftSensor = digitalRead(pinL_Sensor);
  rightSensor = digitalRead(pinR_Sensor);
  
  // car stops at the start position when bumper sensor no trigger
  if ( bumperSensor && countBumper == 0 ) {
    analogWrite(pinL_PWM, ???); //0
    analogWrite(pinR_PWM, ???);//0
  }

  // bumper sensor is triggered at the start position for the 1st time
  else if ( !bumperSensor && countBumper == 0) {
    analogWrite(pinL_PWM, ???);//200
    analogWrite(pinR_PWM, ???);
    countBumper = countBumper + 1;
    delay(350);     //to let the car leave the start position with no miscount - or else the double 0 in the next if 
    //statement will be TRUE and the car will go to the left immediately 
  }
  
  // car is tracking on the white line // 1 on black 0 on white
  else if ( bumperSensor && countBumper == 1) 
  { 
    if ( !leftSensor && !rightSensor ) {
        analogWrite(pinL_PWM, ???);//200
        analogWrite(pinR_PWM, ???);//200
        digitalWrite(pinL_DIR, ???);//0 
        digitalWrite(pinR_DIR, ???);//1
      }
    
    if ( !leftSensor && rightSensor ) {
        analogWrite(pinL_PWM, ???);//200
        analogWrite(pinR_PWM, ???);//200
        digitalWrite(pinL_DIR, ???);//0 - might make this 1 asw, but make the left speed highrt and right speed lower
        digitalWrite(pinR_DIR, ???);  //1
      }
    
    if ( leftSensor && !rightSensor ) {
        analogWrite(pinL_PWM, ???);
        analogWrite(pinR_PWM, ???);
        digitalWrite(pinL_DIR, ???);
        digitalWrite(pinR_DIR, ???);  
      }
    
    if ( leftSensor && rightSensor ) {
        analogWrite(pinL_PWM, ???);
        analogWrite(pinR_PWM, ???);
        digitalWrite(pinL_DIR, ???);
        digitalWrite(pinR_DIR, ???);  
      }
  }
}
