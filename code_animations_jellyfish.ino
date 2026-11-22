#include <FastLED.h>
#include <Adafruit_CircuitPlayground.h>

#define LED_PIN A1 // numéro de la broche
#define NUM_LEDS 100 // nombre de LEDs du ruban

CRGB leds[NUM_LEDS];

uint8_t hue = 0; // pour évoluer la lumière

void setup() {
  CircuitPlayground.begin();
  Serial.begin(115200);
  delay(500);

  FastLED.addLeds<WS2812, LED_PIN, GRB>(leds, NUM_LEDS);
  FastLED.setBrightness(80);
  FastLED.clear();
  FastLED.show();

}

void loop() {
  // DÉTECTION DU MOUVEMENT SELON LES FORCES (STATIQUE, DOUX, INTENSE)
  float x = CircuitPlayground.motionX();
  float y = CircuitPlayground.motionY();
  float z = CircuitPlayground.motionZ();

  static float prevX = x;
  static float prevY = y;
  static float prevZ = z;

  float strength = sqrt(
    pow(x - prevX, 2) + pow(y - prevY, 2) + pow(z - prevZ, 2)
  );

  // ENREGISTRER LES MOUVEMENTS PRÉCÉDENTS
  prevX = x;
  prevY = y;
  prevZ = z;


  // BOUCLE MOUVEMENT STATIQUE
  if (strength < 1) {
    FastLED.clear();
    FastLED.setBrightness(80);

    for (int i = 0; i < 5; i++){
      int position = random(0, NUM_LEDS);
      leds[position] = CRGB(255, 255, 255);
    }
    FastLED.show();
    // BOUCLE MOUVEMENT DOUX
  } else if(strength < 2) {
    FastLED.setBrightness(80);
    fill_rainbow(leds, NUM_LEDS, hue, 5);
    FastLED.show();

    hue++;
    delay(50);

    // BOUCLE MOUVEMENT INTENSE
  } else {
    FastLED.setBrightness(120);
    fill_solid(leds, NUM_LEDS, CRGB(255, 255, 255));
    FastLED.show();
  }
  delay(100);
}
