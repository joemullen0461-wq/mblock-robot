#include <MeMCore.h>

MeUltrasonicSensor ultrasonic(PORT_3);
MeLineFollower floorSensor(PORT_2);

MeDCMotor leftMotor(M1);
MeDCMotor rightMotor(M2);
MeRGBLed leds(7, 2);

const int SPEED = 90;
const float OBSTACLE_CM = 40.0;

void stopRobot() {
  leftMotor.run(0);
  rightMotor.run(0);
}

void setLED(int r, int g, int b) {
  leds.setColor(0, r, g, b);
  leds.show();
}

void setup() {
  Serial.begin(9600);
  stopRobot();
}

void loop() {

  // Priority 1: Edge and lift detection
  if (floorSensor.readSensors() != 3) {
    stopRobot();
    setLED(255, 0, 0);
    return;
  }

  // Stop during ultrasonic measurement
  stopRobot();

  float distance = ultrasonic.distanceCm();

  // Recheck floor after ultrasonic measurement
  if (floorSensor.readSensors() != 3) {
    stopRobot();
    setLED(255, 0, 0);
    return;
  }

  // Priority 2: Obstacle detection
  if (distance < OBSTACLE_CM) {
    stopRobot();
    setLED(255, 255, 0);
    delay(2);
    return;
  }

  // Both conditions clear
  setLED(0, 255, 0);

  leftMotor.run(SPEED);
  rightMotor.run(-SPEED);

  // Monitor floor continuously while moving
  for (int i = 0; i < 30; i++) {

    if (floorSensor.readSensors() != 3) {
      stopRobot();
      setLED(255, 0, 0);
      return;
    }

    delay(2);
  }

  stopRobot();
}
