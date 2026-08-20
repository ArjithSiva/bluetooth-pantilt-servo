/*
  06 - Bluetooth Pan-Tilt Servo Control
  Commands: w/s = tilt up/down, a/d = pan left/right, c = center
*/

#include <Servo.h>
#include <SoftwareSerial.h>

SoftwareSerial BTSerial(2, 3); // RX, TX

Servo panServo;
Servo tiltServo;

int panAngle = 90;
int tiltAngle = 90;
const int STEP = 5;

void setup() {
  Serial.begin(9600);
  BTSerial.begin(9600);
  panServo.attach(5);
  tiltServo.attach(6);
  panServo.write(panAngle);
  tiltServo.write(tiltAngle);
  Serial.println("Pan-tilt ready. Send w/a/s/d/c.");
}

void loop() {
  if (BTSerial.available()) {
    char c = BTSerial.read();
    switch (c) {
      case 'w': tiltAngle = min(tiltAngle + STEP, 180); break;
      case 's': tiltAngle = max(tiltAngle - STEP, 0);   break;
      case 'a': panAngle  = max(panAngle - STEP, 0);    break;
      case 'd': panAngle  = min(panAngle + STEP, 180);  break;
      case 'c': panAngle = 90; tiltAngle = 90;          break;
      default: return;
    }
    panServo.write(panAngle);
    tiltServo.write(tiltAngle);
    Serial.print("Pan: "); Serial.print(panAngle);
    Serial.print("  Tilt: "); Serial.println(tiltAngle);
  }
}
