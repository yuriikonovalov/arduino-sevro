#include <Servo.h>

Servo myservo;
int servoPin = 9;
int angle = 90;
bool moveIncreasing = false;
bool moveDecreasing = false;

void applyAngle() {
  myservo.write(angle);
  // Send applied angle to the controll app.
  Serial.print("A:");
  Serial.println(angle);
  delay(10);
}

void handleMoveCommand(String cmd) {
  if (cmd == "I") {
    moveIncreasing = true;
    moveDecreasing = false;
  } else if (cmd == "D") {
    moveIncreasing = false;
    moveDecreasing = true;
  } else if (cmd == "S") {
    moveIncreasing = false;
    moveDecreasing = false;
  }
}

int extractDegrees(String cmd) {
  return cmd.substring(2).toInt();
}

void handleMoveOnceCommand(String cmd) {
  String command = cmd.substring(0, 2);
  int degrees = extractDegrees(cmd);
  if (command == "I:") {
    angle += degrees;
    if (angle > 180) angle = 180;
  } else if (command == "D:") {
    angle -= degrees;
    if (angle < 0) angle = 0;
  }
  applyAngle();
}

void handleInitCommand(String cmd) {
  if (cmd.substring(0, 4) == "INIT") {
    myservo.detach();
    // Substring from index 2 because the command pattern is 'INIT:66', where 66 is the angle to set the servo to.
    moveDecreasing = false;
    moveIncreasing = false;
    angle = cmd.substring(5).toInt();
    applyAngle();
    myservo.attach(servoPin);
  }
}

void handleMoveToCenterCommand(String cmd) {
  if (cmd == "T90") {
    moveDecreasing = false;
    moveIncreasing = false;
    bool needToIncrease = angle < 90;
    while (angle != 90) {
      if (needToIncrease) {
        angle += 1;
      } else {
        angle -= 1;
      }
      applyAngle();
      delay(10);
    }
  }
}

void listenToCommands() {
  if (Serial.available()) {
    String cmd = Serial.readStringUntil('\n');
    handleInitCommand(cmd);
    handleMoveOnceCommand(cmd);
    handleMoveToCenterCommand(cmd);
    handleMoveCommand(cmd);
  }
}

void moveServoIfActive() {
  if (moveIncreasing && angle < 180) {
    angle += 1;
    if (angle > 180) angle = 180;
    applyAngle();
    delay(10);
  } else if (moveDecreasing && angle > 0) {
    angle -= 1;
    if (angle < 0) angle = 0;
    applyAngle();
    delay(10);
  }
}

void setup() {
  Serial.begin(9600);
}

void loop() {
  listenToCommands();
  moveServoIfActive();
}