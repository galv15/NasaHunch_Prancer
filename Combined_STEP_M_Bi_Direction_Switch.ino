#include <Stepper.h>

// 28BYJ-48 steps per full revolution
//const int stepsPerRevolution = 2048;
const int stepsPerRevolution = 500; 
const int LimitSwitch = 21;
int LimitSwitchState;
int State = 0;
// Initialize the stepper library on pins 8 through 11
// Note: Sequence 8, 10, 9, 11 is often used for 28BYJ-48
Stepper myStepper(stepsPerRevolution, 8, 10, 9, 11);

void setup() {
  // Set speed in RPM
  myStepper.setSpeed(10);
  // set up the pin output
  pinMode(2, OUTPUT);
  pinMode(3, OUTPUT);
  pinMode(4, OUTPUT);
  pinMode(9, OUTPUT);
  pinMode(20, OUTPUT);
  pinMode(21, INPUT);
}

void loop() {
  LimitSwitchState = digitalRead(LimitSwitch);
  //delay (10000);
  digitalWrite (2, HIGH);
  //if (LimitSwitchState == LOW){
    
    //digitalWrite (2,HIGH);
    //digitalWrite(20,LOW);}
    //else { 
    //digitalWrite(2,LOW);
    //digitalWrite(20,HIGH);}
    //delay (5000);}
  // LED on
  //digitalWrite(2, HIGH);
  switch (State){
      case (0):
        while (LimitSwitchState == LOW){
    // Control DC motor CW
          digitalWrite(3, HIGH);
          digitalWrite(4, LOW);
          LimitSwitchState = digitalRead(LimitSwitch);
            if (LimitSwitchState == HIGH){
              digitalWrite(20, HIGH);
            }
        }
      break;
      case(1):
      // stop motor for 2 sec
      //digitalWrite(2, LOW);
        digitalWrite(3, LOW);
        digitalWrite(4, LOW);
        delay(2000);
        // Rotate 1 revolution clockwise lock system
        myStepper.step(stepsPerRevolution);
        delay(1000);
      break;
      case(2):
      // Control DC motor CCW
      //digitalWrite(2, HIGH);
        digitalWrite(3, LOW);
        digitalWrite(4, HIGH);
        delay(60000);
      break;
      case (3):
      // stop motor for 2 sec
      //digitalWrite(2, LOW);
        digitalWrite(3, LOW);
        digitalWrite(4, LOW);
        delay(1000);
      // Rotate 1 revolution counter-clockwise
        myStepper.step(-stepsPerRevolution);
        delay(1000);
      break;
      case(4):
        State = -1;
        delay (1000);
        digitalWrite (20, LOW);
        digitalWrite (2, LOW);
      break;  
  }
 delay (500);
 State = State + 1;

}