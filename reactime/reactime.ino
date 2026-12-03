#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// ---------- settings ----------
const uint8_t LCD_ADDR   = 0x27;   
const uint8_t BUTTON_PIN = 2;
const uint8_t BUZZER_PIN = 8;
const bool BUZZER_ACTIVE = true;
const unsigned long MIN_WAIT_MS = 2000;   
const unsigned long MAX_WAIT_MS = 6000;   
const unsigned long BEEP_MS     = 150;   
const unsigned long TIMEOUT_MS  = 3000;  
const unsigned long RESULT_MS   = 5000;   
// ------------------------------

LiquidCrystal_I2C lcd(LCD_ADDR, 16, 2);

unsigned long bestTime = 0;   
bool startNow = false;        

bool buttonDown() {
  return digitalRead(BUTTON_PIN) == LOW;   
}



bool heldFor(unsigned long ms) {
  unsigned long t = millis();
  while (millis() - t < ms) {
    if (!buttonDown()) return false;
  }
  return true;
}



void waitForRelease() {
  unsigned long upSince = millis();
  while (millis() - upSince < 60) {
    if (buttonDown()) upSince = millis();   
  }
}


void waitForPress() {
  while (true) {
    if (buttonDown() && heldFor(20)) break;
  }
  waitForRelease();
}

void beepOn() {
  if (BUZZER_ACTIVE) digitalWrite(BUZZER_PIN, HIGH);
  else tone(BUZZER_PIN, 2000);
}

void beepOff() {
  if (BUZZER_ACTIVE) digitalWrite(BUZZER_PIN, LOW);
  else noTone(BUZZER_PIN);
}

void showLines(const char *top, const char *bottom) {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print(top);
  lcd.setCursor(0, 1);
  lcd.print(bottom);
}

const char *messageFor(unsigned long ms) {
  if (ms < 150) return "Superhuman!";
  if (ms < 200) return "Lightning fast!";
  if (ms < 250) return "Great reflexes!";
  if (ms < 300) return "Nice!";
  if (ms < 400) return "Not bad";
  if (ms < 600) return "Bit slow...";
  return "Wake up! :)";
}

void setup() {
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  pinMode(BUZZER_PIN, OUTPUT);
  beepOff();

  lcd.init();
  lcd.backlight();

  randomSeed(analogRead(A0));   

  showLines("Reaction Test", "Press to start");
}

void loop() {

  if (!startNow) waitForPress();
  startNow = false;
  showLines("Get ready...", "Wait for beep");


  unsigned long waitTime = random(MIN_WAIT_MS, MAX_WAIT_MS);
  unsigned long waitStart = millis();
  while (millis() - waitStart < waitTime) {
    if (buttonDown() && heldFor(20)) {   
      showLines("Too soon!", "Press to retry");
      waitForRelease();
      return;   
    }
  }


  beepOn();
  unsigned long start = micros();
  bool beeping = true;
  bool pressed = false;
  unsigned long reaction = 0;

  while (true) {
    unsigned long elapsedMs = (micros() - start) / 1000;

    if (beeping && elapsedMs >= BEEP_MS) {
      beepOff();
      beeping = false;
    }

    if (buttonDown()) {
      unsigned long hitMs = elapsedMs;   
      if (heldFor(10)) {                 
        reaction = hitMs;
        pressed = true;
        break;
      }
    }

    if (elapsedMs >= TIMEOUT_MS) break;
  }
  beepOff();

  if (!pressed) {
    showLines("Too slow! >3s", "Press to retry");
    waitForRelease();   
    return;
  }

  waitForRelease();

  bool newBest = (bestTime == 0 || reaction < bestTime);
  if (newBest) bestTime = reaction;

  char top[17];
  snprintf(top, sizeof(top), "Time: %lu ms", reaction);
  showLines(top, newBest ? "New best score!" : messageFor(reaction));

  delay(2000);
  char bottom[17];
  snprintf(bottom, sizeof(bottom), "Best: %lu ms", bestTime);
  showLines(newBest ? messageFor(reaction) : top, bottom);

  unsigned long shownAt = millis();
  while (millis() - shownAt < RESULT_MS) {
    if (buttonDown() && heldFor(20)) {
      waitForRelease();
      startNow = true;
      return;
    }
  }
  showLines("Reaction Test", "Press to start");
}