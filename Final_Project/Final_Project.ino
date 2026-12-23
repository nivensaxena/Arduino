#include <LiquidCrystal.h>

// RS, E, D4, D5, D6, D7
LiquidCrystal lcd(12, 11, 5, 4, 3, 2);

// constant variables
const int BTN_PIN = 9;
const int BUZZER_PIN = 8;

//positioning of the dino
byte dino[8] = {
  B00111,
  B00101,
  B00111,
  B10110,
  B11111,
  B01110,
  B01010,
  B01000
};

//positioning of the cactus
byte cactus[8] = {
  B00100,
  B00101,
  B10101,
  B10111,
  B11100,
  B00100,
  B00100,
  B00100
};

// variables
int cactusX = 15;
int airTime = 0;
int score = 0;
int gameSpeed = 180;
bool jumping = false;
bool dead = false;
unsigned long prevMillis = 0;

// sound when dino jumps
void jumpSound() {
  tone(BUZZER_PIN, 660, 45);
  delay(45);
  tone(BUZZER_PIN, 988, 70);
}

// sound when player gets a point
void pointSound() {
  tone(BUZZER_PIN, 1047, 60);
  delay(65);
  tone(BUZZER_PIN, 1319, 90);
}

// sound when dino dies and player loses
void deathSound() {
  tone(BUZZER_PIN, 440, 120);
  delay(130);
  tone(BUZZER_PIN, 349, 120);
  delay(130);
  tone(BUZZER_PIN, 262, 280);
  delay(290);
  noTone(BUZZER_PIN);
}

// all positioning in beggining of round
void startGame() {
  cactusX = 15;
  airTime = 0;
  score = 0;
  gameSpeed = 180;
  jumping = false;
  dead = false;
  lcd.clear();
}

// setup at only the beggining of round
void setup() {
  pinMode(BTN_PIN, INPUT_PULLUP);
  pinMode(BUZZER_PIN, OUTPUT);

  lcd.begin(16, 2);
  lcd.createChar(0, dino);
  lcd.createChar(1, cactus);

  lcd.setCursor(0, 0);
  lcd.print("DINO RUNNER");
  lcd.setCursor(0, 1);
  lcd.print("Press button...");

  while (digitalRead(BTN_PIN) == HIGH);
  jumpSound();
  delay(200);
  startGame();
}

// events happening during rest of the round
void loop() {
  bool btnDown = (digitalRead(BTN_PIN) == LOW);

  if (dead) {
    lcd.setCursor(0, 0);
    lcd.print("GAME OVER  S:");
    lcd.print(score);
    lcd.setCursor(0, 1);
    lcd.print("Retry? Press btn");

    if (btnDown) {
      jumpSound();
      delay(200);
      startGame();
    }
    return;
  }

  if (btnDown && !jumping) {
    jumping = true;
    airTime = 2;
    jumpSound();
  }

  if (millis() - prevMillis >= (unsigned long)gameSpeed) {
    prevMillis = millis();

    if (cactusX == 1 && !jumping) {
      dead = true;
      deathSound();
      return;
    }

    lcd.clear();

    // draw dino
    lcd.setCursor(1, jumping ? 0 : 1);
    lcd.write(byte(0));

    if (jumping && --airTime <= 0) {
      jumping = false;
    }

    // draw cactus
    lcd.setCursor(cactusX, 1);
    lcd.write(byte(1));

    if (--cactusX < 0) {
      cactusX = random(12, 16);
      score++;

      if (score % 10 == 0) {
        pointSound();
      }
      if (gameSpeed > 85) {
        gameSpeed -= 5;
      }
    }

    lcd.setCursor(12, 0);
    lcd.print(score);
  }
}