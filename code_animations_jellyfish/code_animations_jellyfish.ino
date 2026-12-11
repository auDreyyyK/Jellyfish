#include <FastLED.h>
#include <Adafruit_CircuitPlayground.h>

#define LED_PIN A1
#define NUM_LEDS 100

CRGB leds[NUM_LEDS];

// --- VARIABLES DU MODE STATIQUE ---
int twinkleBright[NUM_LEDS];
int twinkleDir[NUM_LEDS];
unsigned long twinkleLast[NUM_LEDS];
unsigned long twinkleWait[NUM_LEDS];

// --- VARIABLES DES VAGUES LUMINEUSES ---
float wavePhase = 0.0;
float colorPhase = 0.0;
unsigned long lastWaveUpdate = 0;

// --- NOUVELLE PALETTE DE COULEURS ---
// Orange -> Jaune avec une touche de rose
const CRGBPalette16 warmPalette(
  CRGB(255, 90, 0),
  CRGB(255, 110, 0),
  CRGB(255, 130, 0),
  CRGB(255, 160, 0),
  CRGB(255, 190, 0),
  CRGB(255, 220, 0),
  CRGB(255, 240, 0),
  CRGB(255, 220, 0),
  CRGB(255, 190, 0),
  CRGB(255, 160, 0),
  CRGB(255, 120, 0),
  CRGB(255, 90, 0),
  CRGB(255, 75, 40),
  CRGB(255, 90, 130),
  CRGB(255, 80, 65),
  CRGB(255, 90, 0)
);

// --- VARIABLES DE DÉTECTION DU MOUVEMENT ---
float smoothMotion = 0.0;
unsigned long lastFastTime = 0;
unsigned long lastGentleTime = 0;

int currentMode = 0;

// 0 = Statique
// 1 = Doux
// 2 = Intense

void setup() {
  CircuitPlayground.begin();
  Serial.begin(115200);

  // INITIALISATION DE LA GUIRLANDE
  FastLED.addLeds<WS2812B, LED_PIN, RGB>(leds, NUM_LEDS);
  FastLED.setBrightness(85);
  FastLED.clear();
  FastLED.show();

  randomSeed(analogRead(A4));

  for (int i = 0; i < NUM_LEDS; i++) {
    twinkleBright[i] = 0;
    twinkleDir[i] = 0;
    twinkleWait[i] = random(100, 1200);
    twinkleLast[i] = millis();
  }

  // Éviter de déclencher les vagues au démarrage
  lastFastTime = millis() - 1200UL;
  lastGentleTime = millis() - 1800UL;
}

void loop() {
  unsigned long now = millis();

  // 1. DÉTECTION DU MOUVEMENT
  float x = CircuitPlayground.motionX();
  float y = CircuitPlayground.motionY();
  float z = CircuitPlayground.motionZ();

  float totalAccel = sqrt(x * x + y * y + z * z);
  float rawMotion = abs(totalAccel - 9.8);

  // Réduction du bruit de l'accéléromètre
  if (rawMotion > smoothMotion) {
    smoothMotion = (smoothMotion * 0.4)
                 + (rawMotion * 0.6);
  } else {
    smoothMotion = (smoothMotion * 0.92)
                 + (rawMotion * 0.08);
  }

  // 2. DÉTERMINER LE TYPE DE MOUVEMENT
  if (smoothMotion > 2.8f) {    
    lastFastTime = now;
    lastGentleTime = now;
  } else if (smoothMotion > 1.2f) {
    lastGentleTime = now;
  }

  int targetMode = 0;

  if (now - lastFastTime < 1200) {
    targetMode = 2;
  } else if (now - lastGentleTime < 1800) {
    targetMode = 1;
  } else {
    targetMode = 0;
  }

  // Réinitialiser le scintillement
  // lors du retour au mode statique
  if (targetMode == 1 && currentMode != 1) {
    FastLED.clear();
    FastLED.show();

    for (int i = 0; i < NUM_LEDS; i++) {
      twinkleBright[i] = 0;
      twinkleDir[i] = 0;
      twinkleWait[i] = random(50, 900);
      twinkleLast[i] = now;
    }
  }

  currentMode = targetMode;

  static unsigned long lastDebug = 0;

  if (now - lastDebug >= 100UL) {
    lastDebug = now;

    if (Serial) {
      Serial.print("Mouvement : ");
      Serial.print(smoothMotion);
      Serial.print(" | Mode : ");
      Serial.println(currentMode);
    }
  }

  // 3. EXÉCUTER L'ANIMATION
  if (currentMode == 0) {
    // Statique : dégradé jaune-orange-rouge
    runWaves(now, false);

  } else if (currentMode == 1) {
    // Mouvement lent : scintillements jaunes dorés
    runTwinkle(now);

  } else {
    // Mouvement rapide : vagues jaunes rapides
    runWaves(now, true);
  }
}

// --- MODE 0 : SCINTILLEMENT JAUNE DORÉ ---
void runTwinkle(unsigned long now) {

  bool updated = false;

  for (int i = 0; i < NUM_LEDS; i++) {

    if (twinkleDir[i] == 0) {

      if (now - twinkleLast[i] >= twinkleWait[i]) {
        twinkleDir[i] = 1;
        twinkleLast[i] = now;
      }

    } else if (now - twinkleLast[i] >= 8) {

      twinkleLast[i] = now;
      twinkleBright[i] += twinkleDir[i] * 25;

      if (twinkleBright[i] >= 255) {
        twinkleBright[i] = 255;
        twinkleDir[i] = -1;

      } else if (twinkleBright[i] <= 0) {
        twinkleBright[i] = 0;
        twinkleDir[i] = 0;
        twinkleWait[i] = random(200, 1800);
      }

      // NOUVELLE COULEUR : JAUNE DORÉ
      uint8_t r = twinkleBright[i];
      uint8_t g = (twinkleBright[i] * 210) / 255;
      uint8_t b = 0;

      leds[i] = CRGB(r, g, b);
      updated = true;
    }
  }

  if (updated) {
    FastLED.show();
  }
}

// --- MODES 1 ET 2 : VAGUES LUMINEUSES ---
void runWaves(unsigned long now, bool fastYellowMode) {

  unsigned long frameInterval = fastYellowMode ? 10 : 20;

  if (now - lastWaveUpdate >= frameInterval) {

    lastWaveUpdate = now;

    // Vitesse des vagues
    float speed = fastYellowMode ? 0.34 : 0.07;

    wavePhase += speed;

    if (wavePhase >= TWO_PI * 2) {
      wavePhase -= TWO_PI * 2;
    }

    // Évolution des couleurs
    colorPhase += 0.025;

    if (colorPhase >= TWO_PI) {
      colorPhase -= TWO_PI;
    }

    float colorBlend = (sin(colorPhase) + 1.0) * 0.5;

    uint8_t baseColor = (uint8_t)(colorBlend * 225);

    for (int i = 0; i < NUM_LEDS; i++) {

      float angle = (i * TWO_PI / NUM_LEDS) * 2.0;

      float wave1 = sin(angle - wavePhase);
      float wave2 = sin((angle * 0.5) + (wavePhase * 0.5));

      float combined = (wave1 + wave2) * 0.5;
      float normalized = (combined + 1.0) * 0.5;

      float contrast = fastYellowMode ? 2.8 : 1.8;

      uint8_t brightness =
        (uint8_t)(pow(normalized, contrast) * 255);

      if (fastYellowMode) {

        // VAGUES JAUNES RAPIDES
        uint8_t r = brightness;
        uint8_t g = (brightness * 230) / 255;
        uint8_t b = 0;

        leds[i] = CRGB(r, g, b);

      } else {

        // MODE LENT : JAUNE → ORANGE → ROUGE → JAUNE
        float progression = (now % 4000UL) / 2000.0f;

        // Aller-retour entre 0 et 1
        if (progression > 1.0f) {
          progression = 2.0f - progression;
        }

        // Garder les couleurs visibles même au creux des vagues
        uint8_t lumi = 80 + (uint16_t)brightness * 175 / 255;

        uint8_t r = lumi;
        uint8_t g = (uint8_t)(lumi * (1.0f - progression));

        leds[i] = CRGB(r, g, 0);
      }
    }

    FastLED.show();
  }
}