#include <MeMCore.h>

MeUltrasonicSensor ultrasonic(PORT_3);
MeRGBLed leds(7, 2);

void setup() {
  Serial.begin(9600);
}

void loop() {
  float d = ultrasonic.distanceCm();

  Serial.println(d);

  if (d < 40) {
    leds.setColor(0, 255, 0, 0);
  }
  else if (d < 400) {
    leds.setColor(0, 0, 255, 0);
  }
  else {
    leds.setColor(0, 0, 0, 255);
  }

  leds.show();
  delay(100);
}
