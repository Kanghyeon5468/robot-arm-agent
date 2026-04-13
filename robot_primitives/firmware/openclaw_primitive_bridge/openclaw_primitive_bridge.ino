#include <Wire.h>
#include "PCA9685.h"

ServoDriver servo;

const int SHOULDER_L = 14;
const int SHOULDER_R = 13;
const int ELBOW = 7;
const int WRIST = 4;
const int ROTATE = 10;
const int GRIP = 16;

const unsigned long SERIAL_BAUD = 115200;

const int SHOULDER_MIN = 45;
const int SHOULDER_MAX = 135;
const int ELBOW_MIN = 40;
const int ELBOW_MAX = 150;
const int WRIST_MIN = 30;
const int WRIST_MAX = 150;
const int GRIP_MIN = 20;
const int GRIP_MAX = 120;
const int ROTATE_MIN = 60;
const int ROTATE_MAX = 120;

const int HOME_SHOULDER = 90;
const int HOME_ELBOW = 90;
const int HOME_WRIST = 90;
const int HOME_GRIP = 90;
const int ROTATE_STOP = 90;

String inputLine = "";

int shoulderAngle = HOME_SHOULDER;
int elbowAngle = HOME_ELBOW;
int wristAngle = HOME_WRIST;
int gripAngle = HOME_GRIP;
int rotateAngle = ROTATE_STOP;

int clampInt(int value, int minimumValue, int maximumValue) {
  if (value < minimumValue) return minimumValue;
  if (value > maximumValue) return maximumValue;
  return value;
}

void applyShoulder(int angle) {
  shoulderAngle = clampInt(angle, SHOULDER_MIN, SHOULDER_MAX);
  servo.setAngle(SHOULDER_L, shoulderAngle);
  servo.setAngle(SHOULDER_R, 180 - shoulderAngle);
}

void applyElbow(int angle) {
  elbowAngle = clampInt(angle, ELBOW_MIN, ELBOW_MAX);
  servo.setAngle(ELBOW, elbowAngle);
}

void applyWrist(int angle) {
  wristAngle = clampInt(angle, WRIST_MIN, WRIST_MAX);
  servo.setAngle(WRIST, wristAngle);
}

void applyGrip(int angle) {
  gripAngle = clampInt(angle, GRIP_MIN, GRIP_MAX);
  servo.setAngle(GRIP, gripAngle);
}

void applyRotateRaw(int angle) {
  rotateAngle = clampInt(angle, ROTATE_MIN, ROTATE_MAX);
  servo.setAngle(ROTATE, rotateAngle);
}

void stopRotate() {
  applyRotateRaw(ROTATE_STOP);
}

void homeAll() {
  applyShoulder(HOME_SHOULDER);
  applyElbow(HOME_ELBOW);
  applyWrist(HOME_WRIST);
  applyGrip(HOME_GRIP);
  stopRotate();
}

bool parseTwoArgCommand(const String& line, String& keyword, String& arg1, int& arg2) {
  int firstSpace = line.indexOf(' ');
  if (firstSpace < 0) return false;
  int secondSpace = line.indexOf(' ', firstSpace + 1);
  if (secondSpace < 0) return false;

  keyword = line.substring(0, firstSpace);
  keyword.trim();

  arg1 = line.substring(firstSpace + 1, secondSpace);
  arg1.trim();
  arg1.toLowerCase();

  String numberText = line.substring(secondSpace + 1);
  numberText.trim();
  arg2 = numberText.toInt();
  return true;
}

bool moveJointTo(const String& joint, int angle) {
  if (joint == "shoulder") {
    applyShoulder(angle);
    return true;
  }
  if (joint == "elbow") {
    applyElbow(angle);
    return true;
  }
  if (joint == "wrist") {
    applyWrist(angle);
    return true;
  }
  if (joint == "grip") {
    applyGrip(angle);
    return true;
  }
  if (joint == "rotate") {
    applyRotateRaw(angle);
    return true;
  }
  return false;
}

bool stepJointBy(const String& joint, int delta) {
  if (joint == "shoulder") {
    applyShoulder(shoulderAngle + delta);
    return true;
  }
  if (joint == "elbow") {
    applyElbow(elbowAngle + delta);
    return true;
  }
  if (joint == "wrist") {
    applyWrist(wristAngle + delta);
    return true;
  }
  if (joint == "grip") {
    applyGrip(gripAngle + delta);
    return true;
  }
  if (joint == "rotate") {
    applyRotateRaw(rotateAngle + delta);
    return true;
  }
  return false;
}

void printState() {
  Serial.print("STATE {\"shoulder\":");
  Serial.print(shoulderAngle);
  Serial.print(",\"elbow\":");
  Serial.print(elbowAngle);
  Serial.print(",\"wrist\":");
  Serial.print(wristAngle);
  Serial.print(",\"grip\":");
  Serial.print(gripAngle);
  Serial.print(",\"rotate\":");
  Serial.print(rotateAngle);
  Serial.println("}");
}

void handleCommand(String cmd) {
  cmd.trim();
  if (cmd.length() == 0) return;

  if (cmd == "RESET") {
    inputLine = "";
    Serial.println("OK RESET");
    return;
  }

  if (cmd == "HOME") {
    homeAll();
    Serial.println("OK HOME");
    return;
  }

  if (cmd == "STOP") {
    homeAll();
    Serial.println("OK STOP");
    return;
  }

  if (cmd == "GET_STATE") {
    printState();
    return;
  }

  String keyword;
  String joint;
  int value = 0;
  if (!parseTwoArgCommand(cmd, keyword, joint, value)) {
    Serial.println("ERR bad command");
    return;
  }

  keyword.toUpperCase();

  if (keyword == "MOVE") {
    if (moveJointTo(joint, value)) {
      Serial.print("OK MOVE ");
      Serial.println(joint);
      return;
    }
    Serial.println("ERR unknown joint");
    return;
  }

  if (keyword == "STEP") {
    if (stepJointBy(joint, value)) {
      Serial.print("OK STEP ");
      Serial.println(joint);
      return;
    }
    Serial.println("ERR unknown joint");
    return;
  }

  if (keyword == "SPIN") {
    if (joint == "rotate") {
      applyRotateRaw(ROTATE_STOP + value);
      Serial.println("OK SPIN rotate");
      return;
    }
    Serial.println("ERR SPIN only supports rotate");
    return;
  }

  Serial.println("ERR unknown command");
}

void setup() {
  Wire.begin();
  Serial.begin(SERIAL_BAUD);

  servo.init(0x7f);
  delay(500);

  homeAll();
  Serial.println("OpenClaw primitive bridge ready");
}

void loop() {
  while (Serial.available() > 0) {
    char c = (char)Serial.read();
    if (c == '\n' || c == '\r') {
      if (inputLine.length() > 0) {
        handleCommand(inputLine);
        inputLine = "";
      }
    } else {
      inputLine += c;
    }
  }
}
