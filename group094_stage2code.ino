/*
ELEC1100 Your Lab#06 & Project Template

To program the car tracking the white line on a dark mat

Group No. (number of your project box): 94
Group Member 1 (name & SID): JAI, Joel James 21375587
Group Member 2 (name & SID): WONGSO, Rubin Wijaya 21357157

REVAMPED CODE VERSION 2 
CODE LAST EDITED: 26/11 10.34 - JOELJAI
THIS IS THE CODE FOR THE CAR (FINAL DEMO)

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

const int pinR_PWM = 5;         //pin D11: right motor speed //the right motor is on the right side of the hbridge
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
int speed = 200;
int turnspeed = speed;//speed * 3/4;
unsigned long start = 0;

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
unsigned long cb10end = 0;
//360 degree turn
unsigned long stage1end = 0;
bool turn360 = false;
int turn360counter = 0;
int left90count = 0;
unsigned long turn360start = 0;
unsigned long coolDownTime360 = 0;
bool spin360Started = false;
unsigned long turn360ended = 0;
bool turnleftTruepost360 = false;


unsigned long curveTurnS2End = 0;

unsigned long leftTurnIgnore1 = 0;
int turnSquareCount = 0;
bool exitSquare = false;
unsigned long squareTurnEnd = 0;
bool ledToggle = 0;
bool endGame = false;
unsigned long endGameCount = 0;

const int sensorPins[] = {pinB_Sensor,pinL_Sensor,pinR_Sensor,pinR2_Sensor,pinL2_Sensor,pinC_Sensor};

bool post360Cleared = false;
bool squareArmed = true;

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
  scan();
    
  // car stops at the start position when bumper sensor no trigger
  if ( bumperSensor && countBumper == 0 ) {
    stopCar();
  }

  // bumper sensor is triggered at the start position for the 1st time
  else if ( !bumperSensor && countBumper == 0) {
    goStraight(1);
    delay(150); //350 200 150
    start = millis();
    countBumper = 7;
    //tone(pinBuzz, 2000, 300);//to let the car leave the start position with no miscount - or else the double 0 in the next if 
    //statement will be TRUE and the car will go to the left immediately 
  }

   //stage 2
  else if (bumperSensor && countBumper == 7) {
    if (!leftSecondSensor && !leftSensor) {
      goStraight(75); // tried 60 85 75
      turnCar(-1,250); //tried -- 600 500 510, 560, 545 speed 200: 200 250
      goStraight(100); //tried 20 100
      turnCar(-1,20); //150 170 160 speed 200: 30 60 45 30 20
      //speed = 200; turnspeed = 200;
      stage1end = millis();
      countBumper++;
    } else {
    linefollow();
    }
  }
 
   else if (bumperSensor && countBumper == 8) {
    if (millis() - stage1end > 150) { //250 100 150
      speed = 160; turnspeed = speed;
      linefollow(); 
    }
    if (!rightSensor && !leftSensor && !centreSensor && (!leftSecondSensor && !rightSecondSensor) && millis() - stage1end > 3000) {
      speed = 110; turnspeed = speed;
      turn360 = true;
      spin360Started = false;
      goStraight(140); //90 100 120 110 105 115 145 140//REMOVE THIS TEST CODE ======================================================
      countBumper++;
    } 
  }

else if (bumperSensor && countBumper == 9) {
    if (turn360 && !spin360Started) {
        start360Spin();
    }
    if (spin360Started && millis() - turn360start >= 1415) { //1550 1490 1470 1430 1400 1000 1360 1345 1320 1345 1360 1390 1380 1400 1400 1380 1480 1400 1420 1415
        stopCar();
        turn360 = false;
        spin360Started = false;
        turn360ended = millis();
        post360Cleared = false;

        countBumper = 10; //no ++ to avoid repeat incrementing
        return;
    }
}

  //right after 360 degree turns
  else if (bumperSensor && countBumper == 10) {
    speed = 170;
    turnspeed = 170;
    unsigned long after360 = millis() - turn360ended; //done for ez reading

    //first leaving of the 360
    if (!post360Cleared) {
        goStraight(1);

        //both main sensors have returned to dark, 
        if (after360 > 150 && leftSensor && rightSensor) {
            post360Cleared = true;
            digitalWrite(lPin, 1);
        }
    }
    //detect the intended left junction bfore normal line following
    else if ((!leftSensor && !rightSensor) ||
             (!leftSecondSensor && !leftSensor)) {
        goStraight(55); //100 70 80 55
        turnCar(-1, 175); //240 200 165 145 130 100 210 190 175

        countBumper = 11;
        cb10end = millis();
        digitalWrite(lPin, 0);
    }
    else {
        linefollow();
    }
  }
  //turn left after the curve turn
  else if (bumperSensor && countBumper == 11) {
    if (!leftSecondSensor && !leftSensor && millis() - cb10end > 450) { //400 500 450
        goStraight(75);
        turnCar(-1,300); //560 500 450 485 300
        linefollow();
        curveTurnS2End = millis();
        countBumper++;
        digitalWrite(lPin, 1);
      } else {
    linefollow();
    }
  }

//ignores the left turn
  else if (bumperSensor && countBumper == 12) {
    if (!leftSecondSensor && !leftSensor && millis() - curveTurnS2End > 200) { //200
        goStraight(130); // 20 70 100 130
        countBumper++;
        digitalWrite(lPin, 0);
        speed = 150; turnspeed = speed;
        leftTurnIgnore1 = millis();
      } else {
    linefollow();
    }
  }
  //square
  else if (bumperSensor && countBumper == 13) {
    int turnDelaySquare = 205; //250 175 200 300 225 205
    if ((!rightSecondSensor && !rightSensor) && turnSquareCount == 0 && millis() - leftTurnIgnore1 >= 200) {
      goStraight(80);
      speed = 130; turnspeed = speed;
      turnCar(1,330); //545 350 300 200 250 330
      digitalWrite(lPin,1);
      squareTurnEnd = millis();
      turnSquareCount++;
    }
    else if (!leftSecondSensor && turnSquareCount >= 1 && turnSquareCount <= 4 && millis() - squareTurnEnd >= turnDelaySquare && !exitSquare) {

    goStraight(100);
    turnCar(-1, 335);

    turnSquareCount++;
    squareTurnEnd = millis();

    ledToggle = !ledToggle;
    digitalWrite(lPin, ledToggle);

    //exit the square
    } else if (!rightSecondSensor && !rightSensor && turnSquareCount >= 4 && millis() - squareTurnEnd >= turnDelaySquare) { // && turnSquareCount >= 5
      goStraight(100); //30 100
      turnCar(1,335); //exit the square 400 270 310 335 
      goStraight(50);
      countBumper++;
      speed = 200; turnspeed = speed;
      exitSquare = true;
    } else {
      linefollow();
    }
  }
  //after square, ignore the rigth turn
  else if (bumperSensor && countBumper == 14) {
    if (!rightSecondSensor) { // && !rightSensor removed this as there could be a scenario where the white line meets the rightSensor first, triggering a linefollow() function
      goStraight(70);
      linefollow();
      countBumper++;
      digitalWrite(lPin, 1);
    } else {
    linefollow();
    }
  }

  else if (countBumper == 15) {
    if (!bumperSensor && !endGame && millis() - start >= 10000) {
      reverse();
      endGame = true;
      endGameCount = millis();
    }
    if (endGame) {
      if (!rightSecondSensor && !rightSensor && millis() - endGameCount > 300) {
        countBumper = -1;
      }
      invertedlinefollow();
    } else {
    linefollow();
    }
  }
  
  else if (countBumper == -1 && millis() - start >= 10000) {stopCar(); flash(50);}

}

//helper funcs
void linefollow() {
  leftSensor = digitalRead(pinL_Sensor);
  rightSensor = digitalRead(pinR_Sensor);
  if ( !leftSensor && rightSensor) { 
      turnCarLeft(1);
  } 
    else if ( leftSensor && !rightSensor ) {
      turnCarRight(1);
    }
    else {
      goStraight(1);
  }
}

void invertedlinefollow() {
  if ( !leftSensor && rightSensor ) { 
    digitalWrite(pinL_DIR, 1);//0
    digitalWrite(pinR_DIR, 0); 
  } 
    else if ( leftSensor && !rightSensor ) {
      digitalWrite(pinL_DIR, 0);//0
      digitalWrite(pinR_DIR, 1);
    }
    else {
      reverse();
  }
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
  if (millis() - turn180start >= 850) { //turn180counter >= 2 || 950 870 850
    //turnCar(1, 210); //tried 315, 250, 100, 175, 300
    turn180 = false;
    goStraight(1);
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
  analogWrite(pinL_PWM, 150);
  digitalWrite(pinL_DIR, 1);

  analogWrite(pinR_PWM, 150);
  digitalWrite(pinR_DIR, 0);

  turn360start = millis();
  spin360Started = true;
}

void flash(int times) {
  for (int i = 0; i < times; i++) {
    digitalWrite(lPin, 1); delay(150); digitalWrite(lPin, 0); delay(150);
  }
} 

void reverse() {
  analogWrite(pinL_PWM, speed);//200
  analogWrite(pinR_PWM, speed);//200
  digitalWrite(pinL_DIR, 0);//1
  digitalWrite(pinR_DIR, 0);  //1
}

void stopCar() {
  analogWrite(pinL_PWM, 0);
  analogWrite(pinR_PWM, 0);
}

void scan() {
  bumperSensor = digitalRead(pinB_Sensor);
  leftSensor = digitalRead(pinL_Sensor);
  leftSecondSensor = digitalRead(pinL2_Sensor);
  rightSensor = digitalRead(pinR_Sensor);
  rightSecondSensor = digitalRead(pinR2_Sensor);
  centreSensor = digitalRead(pinC_Sensor);
}