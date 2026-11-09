/*
  ELEC1100 Your Lab#06 & Project Template

  To program the car tracking the white line on a dark mat

  Group No. (number of your project box): 94
  Group Member 1 (name & SID): JAI, Joel James 21375587
  Group Member 2 (name & SID):
  
  CODE LAST EDITED: 09/11 3.43 - JOELJAI
  THIS IS THE CODE FOR THE CAR (EARLY DEMO)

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

//OUR CUSTOM VARIABLES
int robotState = 0; //0 - start, 1 - line tracking & junction detection mode, 2 - turning mode, 3 - reverse mode
int turn = 0; //a counter for the first 3 T junctions in stage 1 - will use this variable to iterate through the array tjunctionturns[] to determine whether to turn left or right at each T junction
bool tjunctionturns[] = {0,1,0}; //for the first 3 T junctions in stage 1 - will use turn variable to iterate through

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
    analogWrite(pinL_PWM, 0); //0
    analogWrite(pinR_PWM, 0);//0
  }

  // bumper sensor is triggered at the start position for the 1st time
  else if ( !bumperSensor && countBumper == 0) {
    analogWrite(pinL_PWM, 200);//200
    analogWrite(pinR_PWM, 200); //THIS CODE gives the motors 200/255 speed & STARTS THE CAR FROM THE STARTING LINE
    countBumper = countBumper + 1;
    robotState = 1; //car is now in line tracking mode
    delay(350);     //to let the car leave the start position with no miscount - or else the double 0 in the next if 
    //statement will be TRUE and the car will go to the left immediately 
  }
  
  // car is tracking on the white line // 1 on black 0 on white
  else if ( bumperSensor && countBumper == 1 ) 
  { 
    if ( !leftSensor && !rightSensor ) { //this IF statement is TRUE when both sensors are on white - this is the case for the T junctions
        //analogWrite(pinL_PWM, 200);//200 //consider making variable turn true here
        //analogWrite(pinR_PWM, 200);//200
        //digitalWrite(pinL_DIR, 0);//0 
        //digitalWrite(pinR_DIR, 1);//1 //code was commented out as its not what we want

        if (turn < =2 ) {
          //robotState = 2; //a turn is happening 
          if (!tjunctionturns[turns]) {
            turnCarLeft();
            delay(350);
            turn++;
          } else if (tjunctionturns[turns]) { 
            turnCarRight();
            delay(350);
            turn++;
          }
        }

      }
    
    if ( !leftSensor && rightSensor ) {
        analogWrite(pinL_PWM, 200);//200
        analogWrite(pinR_PWM, 200);//200
        digitalWrite(pinL_DIR, 0);//0 - might make this 1 asw, but make the left speed highrt and right speed lower
        digitalWrite(pinR_DIR, 1);  //1
      }
    
    if ( leftSensor && !rightSensor ) {
        analogWrite(pinL_PWM, 200);//200
        analogWrite(pinR_PWM, 200);//200
        digitalWrite(pinL_DIR, 1);//1
        digitalWrite(pinR_DIR, 0);  //0
      }
    
    if ( leftSensor && rightSensor ) {
        analogWrite(pinL_PWM, 200);//200
        analogWrite(pinR_PWM, 200);//200
        digitalWrite(pinL_DIR, 1);//1
        digitalWrite(pinR_DIR, 1);  //1
      }
  }
}

void turnCarLeft() {
  analogWrite(pinL_PWM, 200);//200
  analogWrite(pinR_PWM, 200);//200
  digitalWrite(pinL_DIR, 0);//0
  digitalWrite(pinR_DIR, 1);  //1
}

void turnCarRight() {
  analogWrite(pinL_PWM, 200);//200
  analogWrite(pinR_PWM, 200);//200
  digitalWrite(pinL_DIR, 1);//1
  digitalWrite(pinR_DIR, 0);  //0
}

void goStraight() {
  analogWrite(pinL_PWM, 200);//200
  analogWrite(pinR_PWM, 200);//200
  digitalWrite(pinL_DIR, 1);//1
  digitalWrite(pinR_DIR, 1);  //1
}