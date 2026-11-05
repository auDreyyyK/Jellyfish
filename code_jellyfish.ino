#include <Adafruit_CircuitPlayground.h>

void setup() {
  CircuitPlayground.begin();
  Serial.begin(115200);
  delay(500);
}

void loop() {
  float x = CircuitPlayground.motionX() / 10.0;
  float y = CircuitPlayground.motionY() / 10.0;
  float z = CircuitPlayground.motionZ() / 10.0;

  float strength = sqrt(x * x + y * y + z * z);

  for (int i = 0 ; i < 10; i++){
    if (strength < 1){
      CircuitPlayground.setPixelColor(i, 255, 0, 0);
    } else if (strength > 1 && strength < 2) {
      CircuitPlayground.setPixelColor(i, 0, 255, 0);
    } else if (strength > 2) {
      CircuitPlayground.setPixelColor(i, 0, 0, 255);
    }
  }


  Serial.print("x: ");
  Serial.print(x);
  Serial.print(" y: ");
  Serial.print(y);
  Serial.print(" z: ");
  Serial.print(z);
  Serial.print(" strength: ");
  Serial.println(strength);

  delay(50);
}