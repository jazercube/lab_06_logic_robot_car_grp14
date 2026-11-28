/*
ELEC1100 Your Lab#06 & Project Template

To program the car tracking the white line on a dark mat

Group No. (number of your project box): 94
Group Member 1 (name & SID): JAI, Joel James 21375587
Group Member 2 (name & SID): WONGSO, Rubin Wijaya 21357157

REVAMPED CODE VERSION 2 
CODE LAST EDITED: 19/11 4.12am - JOELJAI
THIS IS THE CODE FOR THE CAR (EARLY DEMO)

*/

// assign meaningful names to those pins that will be used

const int pinL_Sensor = A5;      //pin A5: left sensor //this sensor is on the left side of the arduino
const int pinB_Sensor = A4;      //pin A4: bumper sensor
const int pinR_Sensor = A3; 
const int pinL2_Sensor = A2;     //pin A3: right sensor //this sensor is on the right side of the arduino
const int pinR2_Sensor = A1;
const int pinC_Sensor = A0;
const int pinBuzz = 2; //buzzer for debugging purposes
const int lPin = 3;


const int pinL_PWM = 9;          //pin D9: left motor speed //the left motor is on the left side of the hbridge
const int pinL_DIR = 10;         //pin D10: left motor direction

const int pinR_PWM = 11;         //pin D11: right motor speed //the right motor is on the right side of the hbridge
const int pinR_DIR = 12;         //pin D12: right motor direction

//define variables to be used in script

int bumperSensor = 1;  // not sensing white
int leftSensor = 1;    // not sensing white
int leftSecondSensor = 1; //not sensing white
int rightSensor = 1;   // not sensing white
int rightSecondSensor = 1;   // not sensing white
int centreSensor = 1;

int countBumper = 0;   // bumper sensor not triggered yet

//custom variables
int speed = 240;
int turnspeed = speed;//speed * 3/4;

/*==================================================================================================================
TO BE FINE TUNED FOR THE CURVE JUNCTIONS*/
const int goStraightDelay = 80;     //perfect
const int turningDelay = 210; // tried 170 250 230 100 120 210
//speed downzising variables
unsigned long speedDownTime = 0; // for after the third junction turn
const int speedDownDuration = 1500; //to be tuned
//curve turn variables
bool turning = false;
unsigned long turnStart = 0;
int turnDirection = 0;// 1 = right -1 = left
bool centreLeftLine = false;
unsigned long turnEnd = 0;
int ninetyTurn = 1;
int turnStartDelay90 = 175;// for the 90 degree crazyturnfollow()
//180 degree turn
bool turn180 = false;
int turn180counter = 0;
bool ignoreTurn = false;
bool turn180speeddec = false;
unsigned long turn180start = 0;
// stage 2 variables
int turnStartDelayS2 = 140;
//360 degree turn
unsigned long stage1end = 0;
bool turn360 = false;
int turn360counter = 0;
int left90count = 0;
unsigned long turn360start = 0;
unsigned long coolDownTime360 = 0;
bool spin360Started = false;


unsigned long curveTurnS2End = 0;

int turnSquare = 0;

const int sensorPins[] = {pinB_Sensor,pinL_Sensor,pinR_Sensor,pinR2_Sensor,pinL2_Sensor,pinC_Sensor};

void setup () {
// define pins as input and output

for (int pin : sensorPins) {
    pinMode(pin, INPUT);
  }

pinMode(pinL_DIR, OUTPUT);
pinMode(pinR_DIR, OUTPUT);

pinMode(pinL_PWM, OUTPUT);
pinMode(pinR_PWM, OUTPUT);

pinMode(lPin, OUTPUT);

// initialize output pins
digitalWrite(pinL_DIR, HIGH);   //forward direction    
digitalWrite(pinR_DIR, HIGH);   //forward direction
analogWrite(pinL_PWM, 0);       //stop at the start position 
analogWrite(pinR_PWM, 0);       //stop at the start position      //stop at the start position 
}

// the loop function runs over and over again forever

void loop() {

  // Arduino is reading the sensor measurements
  bumperSensor = digitalRead(pinB_Sensor);
  leftSensor = digitalRead(pinL_Sensor);
  leftSecondSensor = digitalRead(pinL2_Sensor);
  rightSensor = digitalRead(pinR_Sensor);
  rightSecondSensor = digitalRead(pinR2_Sensor);
  centreSensor = digitalRead(pinC_Sensor);
    
  // car stops at the start position when bumper sensor no trigger
  if ( bumperSensor && countBumper == 0 ) {
    stopCar();
  }

  // bumper sensor is triggered at the start position for the 1st time
  else if ( !bumperSensor && countBumper == 0) {
    goStraight(1);
    countBumper++;
    delay(350);
    //tone(pinBuzz, 2000, 300);//to let the car leave the start position with no miscount - or else the double 0 in the next if 
    //statement will be TRUE and the car will go to the left immediately 
  }

  // car is along task 3 line and heading to task 4 curve turn, and then turns left
  else if ( bumperSensor && countBumper == 1) {
    //reach place to turn left
    if (!rightSensor && !leftSensor) {
      goStraight(goStraightDelay);
      turnCar(-1, turningDelay);
      //tone(pinBuzz, 1500, 150);
      countBumper++; //1 to 2
    }
    linefollow();
  }

  //after task 4 linefollows and trusn rigth at task 5
  else if (bumperSensor && countBumper == 2) {
    if (!rightSensor && !leftSensor) {
      goStraight(goStraightDelay);
      turnCar(1, turningDelay);
      //tone(pinBuzz, 1500, 150);
      countBumper++; //3 to 4   
    }
    linefollow();
  }

  //follow line to task 6 curve and curves turn left
  else if (bumperSensor && countBumper == 3) {
    if (!rightSensor && !leftSensor) {
     goStraight(goStraightDelay);
     turnCar(-1, turningDelay);
     //tone(pinBuzz, 1500, 150);
     countBumper++; //3 to 4
    }
    linefollow();
  }

  else if (bumperSensor && countBumper == 4) {
    linefollow();
    //speed = 110; turnspeed = 110;
    if (speedDownTime == 0) {speedDownTime = millis();}
    //if (millis() - speedDownTime > speedDownDuration) {speed = 110; turnspeed = 110;} 
    if (!rightSecondSensor && !rightSensor) { //hardcoded 
      crazylinefollow(turnStartDelay90);
      countBumper++; //comment this out to cancel out crazylinefollow()
    }
  }

  else if (bumperSensor && countBumper == 5) {
    crazylinefollow(turnStartDelay90);
    if (!turn180speeddec && ninetyTurn >= 19) {
      speed = 110; turnspeed = 110;
      turn180speeddec = true;
    }
    if (turn180speeddec && ninetyTurn >= 20) {
      goStraight(1);
      tone(pinBuzz, 2000, 150);
      digitalWrite(lPin, 1);
      countBumper++;  
    } 
  }

  else if (bumperSensor && countBumper == 6) {
    if (turn180) { 
      if (turnCar180()) {
        //stopCar();
        goStraight(1);
        tone(pinBuzz, 2000, 1500);
        countBumper++;
      } 
    } else {
        if (!ignoreTurn && !rightSecondSensor && !rightSensor) {
          goStraight(1);
          ignoreTurn = true;
        } else if (ignoreTurn && !rightSensor && !centreSensor && !leftSensor) {
          tone(pinBuzz,2000,150);
          goStraight(90);
          turn180 = true;
          turn180start = millis();
        }
        else {linefollow();}
    }
  } 

   //stage 2
  else if (bumperSensor && countBumper == 7) {
    linefollow();
    if (!centreSensor && !leftSecondSensor && !leftSensor && millis() - turn180start > 900) {
      stopCar();
      countBumper = -1;
      flash(50);
      /*goStraight(85); // tried 60 85
      turnCar(-1,545); //tried -- 600 500 510, 560, 545
      goStraight(100); //tried 20 100
      turnCar(-1,160); //150 170 160
      //speed = 200; turnspeed = 200;
      stage1end = millis();
      tone(pinBuzz, 1200, 150);
      countBumper++;
      */
    }
  }
 
   else if (bumperSensor && countBumper == 8) {
    if (millis() - stage1end > 150) { //250 100 150
      speed = 160; turnspeed = speed;
      linefollow(); 
    }
    if (!rightSecondSensor && !rightSensor && !centreSensor && !leftSensor && !leftSecondSensor && millis() - stage1end > 600) {
      speed = 110; turnspeed = speed;
      //speed = 170; turnspeed = 170;
      tone(pinBuzz, 2000, 300);
      goStraight(40); // 
      stopCar();
      turn360 = true;
      spin360Started = false;
      countBumper++;
    } 
  }

  else if (bumperSensor && countBumper == 9) {
    if (turn360 && !spin360Started) {
      start360Spin();
    }

    if (spin360Started && millis() - turn360start >= 1850) {
      stopCar();
      turn360 = false;
      spin360Started = false;

      countBumper++;
    }
  }
  //right after 360 degree turns
  else if (bumperSensor && countBumper == 10) {
    linefollow(); 
    if (!leftSensor && !rightSensor) {
      goStraight(100);
      turnCar(-1, 240);
      linefollow();
      countBumper++;
    }
  }
  //does all the heavy 90 degree turns
  else if (bumperSensor && countBumper == 11) {
    if (!leftSecondSensor && !leftSensor) {
        turnCar(-1,520); //560 500
        linefollow();
        curveTurnS2End = millis();
        countBumper++;
      }
    linefollow();
  }

  else if (bumperSensor && countBumper == 12) {
    if (!leftSecondSensor && !leftSensor && millis() - curveTurnS2End > 150) {
        goStraight(1);
        countBumper++;
      }
    linefollow();
  }

  else if (bumperSensor && countBumper == 13) {
    if (!rightSensor && !leftSensor && !rightSecondSensor&& turnSquare == 0) {
      turnCar(-1,520);
      turnSquare++;
    }
    linefollow();

  }
  //square
  else if (bumperSensor && countBumper == 12) {
    crazylinefollow(turnStartDelayS2);
  }

  else {stopCar(); tone(pinBuzz, 2700, 10000);}

}



//helper funcs
void linefollow() {
  leftSensor = digitalRead(pinL_Sensor);
  rightSensor = digitalRead(pinR_Sensor);
  if ( leftSensor && !rightSensor ) {
    turnCarRight(1);
  } 
    else if  ( !leftSensor && rightSensor) {
      turnCarLeft(1);
    }
    else {
      goStraight(1);
  }
}


void crazylinefollow(int turnStartDelay) {

  //CASE 1: Already turning
  if (turning) {
    // centre sensor has found the white line agaim
    if ((centreLeftLine && !centreSensor && millis() - turnStart > turnStartDelay)) { //might get rid of !centreSesnor
      turning = false;
      turnDirection = 0;
      centreLeftLine = false;
      turnEnd = millis();
      //tone(pinBuzz, 2500, 185);
      linefollow();
      return;
    }
    // continue turning in the samw direction
    turnCar(turnDirection, 1);
    
    if (centreSensor) {
      centreLeftLine = true; 
      } 
    return;
  }
  if (!turning) {
    //CASE 2: detect a new sharp turn
    if (((!rightSensor && !rightSecondSensor) || (!leftSecondSensor && !leftSensor)) && millis() - turnEnd > 300) {
      if (ninetyTurn >=18) {
        goStraight(45); //75 55 45
      } else {goStraight(85);} //tried 80 100 90 85
      turning = true;
      ninetyTurn++;
      //tone(pinBuzz, 1000, 150);
      turnStart = millis();
      if (!leftSecondSensor && !leftSensor) {
        turnDirection = -1;
      }
      else if (!rightSensor && !rightSecondSensor) {
        turnDirection = 1;
      }
      turnCar(turnDirection,1);

      return;
    }
  }
  linefollow();
 }

void turnCar(int dir, int ms) {
  if (dir == -1) {
    turnCarLeft(ms);
  } else if (dir == 1) {
    turnCarRight(ms);
  }
}
void turnCarLeft(int ms) {
  analogWrite(pinL_PWM, turnspeed);//200 //we can change this back to 200 later on 
  analogWrite(pinR_PWM, turnspeed);//200
  digitalWrite(pinL_DIR, 0);//0
  digitalWrite(pinR_DIR, 1);  //1
  delay(ms);
}

void turnCarRight(int ms) {
  analogWrite(pinL_PWM, turnspeed);//200
  analogWrite(pinR_PWM, turnspeed);//200
  digitalWrite(pinL_DIR, 1);//1
  digitalWrite(pinR_DIR, 0);  //0
  delay(ms);
}

void goStraight(int ms) {
  analogWrite(pinL_PWM, speed);//200
  analogWrite(pinR_PWM, speed);//200
  digitalWrite(pinL_DIR, 1);//1
  digitalWrite(pinR_DIR, 1);  //1
  delay(ms);
}

bool turnCar180() {
  
  //if (rightSecondSensor && rightSensor && !centreSensor && leftSensor && leftSecondSensor) {
    //turn180counter++;
  if (millis() - turn180start >= 850) { //turn180counter >= 2 || 950 870 850
    //turnCar(1, 210); //tried 315, 250, 100, 175, 300
    turn180 = false;
    goStraight(1);
    return true;
  } else {
    turnCar(1, 1);
    return false;
  } /*
  if () {
    digitalWrite(pinL_DIR, 1);//1
    digitalWrite(pinR_DIR, 0);  //1
     = false;
  }
  turn180counter++;
  if (turn180counter >= 200) {
    turn180 = false;
    return true;
  }
  turnCar(1, 1);
  return false; */
}

bool turnCar3602() {
 // bbwbb = 
  if (rightSecondSensor && rightSensor && !centreSensor && leftSensor && leftSecondSensor && millis() - coolDownTime360 > 100) {
    
    coolDownTime360 = millis();
    //tone(pinBuzz, 1200, 150);
    turn360counter++;
    if (turn360counter >= 5) {
      turn360 = false;
      return true;
    }
  }
  turnCarRight(1);
  return false;
}

bool turnCar3601() {
  if (millis() - turn360start >= 1850) { //turn180counter >= 2 || 1900 1850
    //turnCar(1, 210)
    turn360 = false;
    goStraight(1);
    linefollow();
    return true;
  } else {
    turnCar(1, 1);
    return false;
  } 
}
void curveTurn(int dir) {
  goStraight(goStraightDelay);
  turnCar(dir, turningDelay);
}

void start360Spin() {
  analogWrite(pinL_PWM, 200);
  digitalWrite(pinL_DIR, 1);

  analogWrite(pinR_PWM, 200);
    digitalWrite(pinR_DIR, -1);

  turn360start = millis();
  spin360Started = true;
}

void flash(int times) {
  for (int i = 0; i < times; i++) {
    digitalWrite(lPin, 1); delay(150); digitalWrite(lPin, 0); delay(150);
  }
} 

void stopCar() {
  analogWrite(pinL_PWM, 0);
  analogWrite(pinR_PWM, 0);
}