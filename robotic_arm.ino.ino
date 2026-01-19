#include <Servo.h>
#include <Stepper.h>

// Servo pins
Servo shoulder;
Servo elbow;
Servo wrist;
Servo gripper;

// Stepper motor configuration
const int stepsPerRevolution = 200; // adjust as per your motor
Stepper baseStepper(stepsPerRevolution, 8, 9, 10, 11);

// Joystick analog pins
const int joyX = A0; // for base rotation
const int joyY = A1; // for shoulder
const int joyZ = A2; // for elbow
const int joyW = A3; // for wrist/gripper

void setup() {
  shoulder.attach(3);
  elbow.attach(5);
  wrist.attach(6);
  gripper.attach(9);

  Serial.begin(9600);
  baseStepper.setSpeed(60); // RPM
}

void loop() {
  // Read joystick values
  int baseVal = analogRead(joyX);
  int shoulderVal = analogRead(joyY);
  int elbowVal = analogRead(joyZ);
  int wristVal = analogRead(joyW);

  // Map joystick to servo angles (0-180)
  shoulder.write(map(shoulderVal, 0, 1023, 0, 180));
  elbow.write(map(elbowVal, 0, 1023, 0, 180));
  wrist.write(map(wristVal, 0, 1023, 0, 180));
  gripper.write(map(wristVal, 0, 1023, 0, 90)); // adjust range for gripper

  // Map joystick X to stepper rotation
  int steps = map(baseVal, 0, 1023, -stepsPerRevolution, stepsPerRevolution);
  baseStepper.step(steps / 50); // small increment for smooth motion

  delay(50);
}
