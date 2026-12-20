// V1.0 - Pending hardware acceptance testing.
// No ultrasonic logic. Test on floor, not a real drop.
#include <MeMCore.h>

MeLineFollower floorSensor(PORT_2);
MeDCMotor leftMotor(M1);
MeDCMotor rightMotor(M2);
MeRGBLed leds(7, 2);

const int SPEED = 90;

void setup() {
  leftMotor.run(0);
  rightMotor.run(0);
}

void loop() {
  int floorState = floorSensor.readSensors();

  if (floorState == 3) {
    // Floor detected: drive forward
    leftMotor.run(SPEED);
    rightMotor.run(-SPEED);
    leds.setColor(0, 0, 255, 0);
  } else {
    // Edge detected or robot lifted
    leftMotor.run(0);
    rightMotor.run(0);
    leds.setColor(0, 255, 0, 0);
  }

  leds.show();
  delay(2);
}
