/*
  Robot Eyes Keychain Companion - classic ESP32 (WROOM-32 dev board) + 1.3" SH1106 OLED
  -------------------------------------------------------------------------
  - Uses FluxGarage_RoboEyes library for smooth autonomous eye movements.
  - Native 1.3" SH1106 support via Adafruit_SH110X template.
  - Onboard BOOT Button (GPIO0) cycles expressions and triggers laugh animations.
  - Every emotion plays for EMOTION_HOLD_MS (2.5 s), then returns to idle.
  - No servos or external wiring needed.

  Wiring:
    OLED VCC -> 3V3       OLED SDA -> GPIO21
    OLED GND -> GND       OLED SCL -> GPIO22
    Trigger  -> Onboard BOOT Button (GPIO0)
*/

#include <Wire.h>
#include <Preferences.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SH110X.h>
#include <FluxGarage_RoboEyes.h>

// ===================== PINS (classic ESP32) =====================
#define OLED_SDA          21  // GPIO21
#define OLED_SCL          22  // GPIO22
#define BUTTON_PIN        0   // Onboard BOOT Button (GPIO0)

// ===================== DISPLAY =====================
#define SCREEN_WIDTH      128
#define SCREEN_HEIGHT     64
#define OLED_RESET        -1
#define I2C_ADDRESS       0x3C  // Default for 1.3" SH1106

// ===================== TIMING =====================
#define EMOTION_HOLD_MS   2500  // how long each emotion plays before returning to idle

Adafruit_SH1106G display = Adafruit_SH1106G(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);
RoboEyes<Adafruit_SH1106G> roboEyes(display);

// ===================== EMOTIONS =====================
enum Emotion {
  EMO_IDLE,
  EMO_HAPPY,
  EMO_CURIOUS,
  EMO_ANNOYED,
  EMO_SAD
};

Emotion currentEmotion = EMO_IDLE;
unsigned long emotionStartTime = 0;

// Button cycle order (independent of the auto-return timeout)
const Emotion emotionCycle[] = { EMO_HAPPY, EMO_CURIOUS, EMO_ANNOYED, EMO_SAD };
const uint8_t CYCLE_LEN = sizeof(emotionCycle) / sizeof(emotionCycle[0]);
uint8_t cycleIdx = 0;

// Button State
unsigned long lastButtonPress = 0;
bool lastButtonState = HIGH;

// ===================== EMOTION SYSTEM =====================
void setEmotion(Emotion e) {
  currentEmotion = e;
  emotionStartTime = millis();

  // Clear anything a previous emotion may have left on
  roboEyes.setHFlicker(OFF, 0);

  switch (e) {
    case EMO_IDLE:
      roboEyes.setMood(DEFAULT);
      roboEyes.setPosition(DEFAULT);
      roboEyes.setIdleMode(ON, 2, 2);
      roboEyes.setCuriosity(ON);
      break;

    case EMO_HAPPY:
      roboEyes.setMood(HAPPY);
      roboEyes.setIdleMode(OFF, 0, 0);
      roboEyes.anim_laugh();
      break;

    case EMO_CURIOUS:
      roboEyes.setMood(DEFAULT);
      roboEyes.setCuriosity(ON);
      roboEyes.setPosition(NE);
      roboEyes.setIdleMode(OFF, 0, 0);
      break;

    case EMO_ANNOYED:
      roboEyes.setMood(ANGRY);
      roboEyes.setIdleMode(OFF, 0, 0);
      roboEyes.setHFlicker(ON, 2);
      break;

    case EMO_SAD:
      roboEyes.setMood(TIRED);
      roboEyes.setIdleMode(OFF, 0, 0);
      roboEyes.setPosition(S);
      break;
  }
}

void updateEmotionLogic() {
  // Auto-return to IDLE after EMOTION_HOLD_MS
  if (currentEmotion != EMO_IDLE && millis() - emotionStartTime >= EMOTION_HOLD_MS) {
    setEmotion(EMO_IDLE);
  }
}

// ===================== BUTTON =====================
void handleButton() {
  bool state = digitalRead(BUTTON_PIN);

  // Active LOW detection on BOOT button (GPIO0)
  if (state == LOW && lastButtonState == HIGH && (millis() - lastButtonPress > 250)) {
    lastButtonPress = millis();

    // Each press advances to the next emotion, even after returning to idle
    setEmotion(emotionCycle[cycleIdx]);
    cycleIdx = (cycleIdx + 1) % CYCLE_LEN;
  }
  lastButtonState = state;
}

// ===================== SETUP =====================
void setup() {
  Serial.begin(115200);

  // Configure onboard button
  pinMode(BUTTON_PIN, INPUT_PULLUP);

  // I2C bus setup
  Wire.begin(OLED_SDA, OLED_SCL);
  Wire.setClock(400000); // 400 kHz fast I2C mode

  // Initialize OLED (SH1106)
  if (!display.begin(I2C_ADDRESS, true)) {
    Serial.println(F("SH1106 not found - check wiring/address (try 0x3D)"));
    while (true) delay(100);
  }

  // Initialize RoboEyes
  roboEyes.begin(SCREEN_WIDTH, SCREEN_HEIGHT, 60);
  roboEyes.setAutoblinker(ON, 3, 2);
  roboEyes.setIdleMode(ON, 2, 2);
  roboEyes.setMood(DEFAULT);
  roboEyes.setCuriosity(ON);

  // RST/EN restarts the board, so save which face comes next in flash
  Preferences prefs;
  prefs.begin("eyes", false);
  cycleIdx = prefs.getUChar("next", 0) % CYCLE_LEN;
  prefs.putUChar("next", (cycleIdx + 1) % CYCLE_LEN);
  prefs.end();

  // Show this start's face, then return to idle as usual
  setEmotion(emotionCycle[cycleIdx]);
  cycleIdx = (cycleIdx + 1) % CYCLE_LEN;
}

// ===================== MAIN LOOP =====================
void loop() {
  roboEyes.update();
  handleButton();
  updateEmotionLogic();
}
