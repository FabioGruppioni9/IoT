#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <avr/sleep.h>
#include <EnableInterrupt.h>

#define NLED 4
#define ERR_LED 6      // assicurati che il LED rosso sia collegato al pin 6 (PWM)
#define NBTN 4
#define POT A0
#define STANDBY 10000  // 10 secondi per entrare in deep-sleep in pre-game
#define NRND 4
#define BUZZ 8
#define T1_INITIAL 5000 // tempo iniziale T1 (ms)
#define MIN_TIME_LIMIT 500 // limite inferiore per timeLimit
#define GAMETIME T1_INITIAL

// Notes (frequenze)
#define C4  262
#define D4  294
#define E4  330
#define F4  349
#define G4  392
#define A4  440
#define B4  494
#define C5  523
#define D5  587
#define E5  659
#define F5  698
#define G5  784

LiquidCrystal_I2C lcd(0x27, 16, 2);

int LED[NLED] = {9, 10, 11, 12};
int BTN[NBTN] = {2, 3, 4, 5};

// Fade for red LED
int currInt = 0;
int fadeAmount = 5;

// Sequence
int seq[NRND];
int seqLED[NRND];
int points = 0;
int playerInput = 0; // count how many times the player push a btn

// difficulty/time
int difficultyLevel = 1; // 1..4 (set by pot)
unsigned long timeLimit = T1_INITIAL; // current T1 in ms
float reductionFactor = 0.90; // factor to reduce timeLimit after each successful round (example)

// time variables
unsigned long int preGameStartTime;
unsigned long int lastActivityTime;
unsigned long int lastDisplayUpdate;
unsigned long int scrollTimer;
unsigned long int inputTimeOutTimer;
unsigned long int potTime;

// variables for buttons state (interrupt flags)
volatile bool btn1_press = false;
volatile bool btn2_press = false;
volatile bool btn3_press = false;
volatile bool btn4_press = false;

volatile unsigned long lastBtnTime[4] = {0,0,0,0};
const unsigned long debounceDelay = 120;  // debounce in ms

// States
bool gameState; // false = preGame, true = game
bool sequenceGenerated = false; // for the sequence
bool waitingForInput = false;
bool preGameInitialized = false;
bool standbyMode = false;
bool showDifficulty = false;

// win/lose
bool checkWin = false;
bool checkLose = false;

/* ===== SUONI ===== */

void btnBuz() {
  tone(BUZZ, C5, 50);
  delay(70);
  noTone(BUZZ);
}

void preGameSound() {
  tone(BUZZ, C5, 200);
  delay(250);
  tone(BUZZ, E5, 200);
  delay(250);
  tone(BUZZ, G5, 200);
  delay(250);
  tone(BUZZ, C5, 200);
  delay(250);
  
  tone(BUZZ, D5, 200);
  delay(250);
  tone(BUZZ, F5, 200);
  delay(250);
  tone(BUZZ, A4, 200);
  delay(250);
  tone(BUZZ, D5, 200);
  delay(250);
  
  tone(BUZZ, E5, 200);
  delay(250);
  tone(BUZZ, G5, 200);
  delay(250);
  tone(BUZZ, E5, 200);
  delay(250);
  tone(BUZZ, C5, 300);
  delay(400);
  
  delay(300);
  
  tone(BUZZ, G4, 150);
  delay(200);
  tone(BUZZ, G4, 150);
  delay(200);
  tone(BUZZ, G4, 150);
  delay(200);
  tone(BUZZ, C5, 600);
  delay(700);
  
  noTone(BUZZ);
}

void winSound() {
  tone(BUZZ, G4, 150);
  delay(180);
  tone(BUZZ, C5, 150);
  delay(180);
  tone(BUZZ, E5, 150);
  delay(180);
  tone(BUZZ, G5, 200);
  delay(230);
  tone(BUZZ, E5, 150);
  delay(180);
  tone(BUZZ, G5, 400);
  delay(450);
  noTone(BUZZ);
}

void loseSound() {
  tone(BUZZ, E5, 200);
  delay(250);
  tone(BUZZ, D5, 200);
  delay(250);
  tone(BUZZ, C5, 200);
  delay(250);
  tone(BUZZ, B4, 200);
  delay(250);
  tone(BUZZ, A4, 400);
  delay(450);
  noTone(BUZZ);
}

/* ===== TEST ===== */

void test(){
  // Test for LEDs
  for(int i = 0; i < NLED; i++){
    digitalWrite(LED[i], HIGH);
    delay(150);
    digitalWrite(LED[i], LOW);
    delay(80);
  }
  digitalWrite(ERR_LED, HIGH);
  delay(100);
  digitalWrite(ERR_LED, LOW);

  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("Test Eseguito!");
  delay(1000);
  lcd.clear();
}

/* ===== INTERRUPT ===== */

void int_BTN1() {
  unsigned long t = millis();
  if (t - lastBtnTime[0] > debounceDelay) {
    btn1_press = true;
    lastBtnTime[0] = t;
  }
}

void int_BTN2() {
  unsigned long t = millis();
  if (t - lastBtnTime[1] > debounceDelay) {
    btn2_press = true;
    lastBtnTime[1] = t;
  }
}

void int_BTN3() {
  unsigned long t = millis();
  if (t - lastBtnTime[2] > debounceDelay) {
    btn3_press = true;
    lastBtnTime[2] = t;
  }
}

void int_BTN4() {
  unsigned long t = millis();
  if (t - lastBtnTime[3] > debounceDelay) {
    btn4_press = true;
    lastBtnTime[3] = t;
  }
}

/* ===== POTENZIOMETER ===== */

int get_potLevel(){
  // map to 1..4
  return map(analogRead(POT), 0, 1023, 1, 4);
}

void pot(){
  int currPotVal = get_potLevel();

  if(currPotVal != difficultyLevel){
    difficultyLevel = currPotVal;
    potTime = millis();
    lastActivityTime = millis();
    showDifficulty = true;

    // Set reductionFactor based on difficulty (higher difficulty -> greater reduction)
    // Example mapping:
    // level 1: easy -> time reduces slowly (factor 0.95)
    // level 2: medium -> factor 0.90
    // level 3: hard -> factor 0.85
    // level 4: impossible -> factor 0.80
    switch(difficultyLevel){
      case 1:
        reductionFactor = 0.95;
        break;
      case 2:
        reductionFactor = 0.90;
        break;
      case 3:
        reductionFactor = 0.85;
        break;
      case 4:
        reductionFactor = 0.80;
        break;
    }

    // update base timeLimit according to difficulty so that higher difficulty -> less initial time
    // e.g. T1_initial scaled by (100 - (level-1)*10) %
    timeLimit = (unsigned long)(T1_INITIAL * (1.0 - (difficultyLevel - 1) * 0.10));
    if(timeLimit < MIN_TIME_LIMIT) timeLimit = MIN_TIME_LIMIT;

    lcd.clear();
    lcd.backlight();
    lcd.setCursor(0, 0);
    lcd.print("Difficulty:");
    lcd.setCursor(0, 1);
    switch(difficultyLevel){
      case 1: lcd.print("Easy"); break;
      case 2: lcd.print("Medium"); break;
      case 3: lcd.print("Hard"); break;
      case 4: lcd.print("Impossible"); break;
    }
  }

  if(showDifficulty && (millis() - potTime > 2000)){
    showDifficulty = false;
    lcd.clear();
    preGameInitialized = false; // re-show welcome text
  }
}

/* ===== SETUP ===== */

void setup() {
  // Serial.begin(9600);
  currInt = 0;
  fadeAmount = 5;
  gameState = false;

  for(int i = 0; i < NLED; i++){
    pinMode(LED[i], OUTPUT);
    pinMode(BTN[i], INPUT_PULLUP);
  }

  enableInterrupt(BTN[0], int_BTN1, FALLING);
  enableInterrupt(BTN[1], int_BTN2, FALLING);
  enableInterrupt(BTN[2], int_BTN3, FALLING);
  enableInterrupt(BTN[3], int_BTN4, FALLING);
  pinMode(BUZZ, OUTPUT);

  pinMode(ERR_LED, OUTPUT);
  test();

  // seed random with floating analog pin
  randomSeed(analogRead(A3));

  set_sleep_mode(SLEEP_MODE_PWR_DOWN);
  preGameStartTime = millis();
  lastActivityTime = millis();
  lastDisplayUpdate = millis();
  scrollTimer = millis();
  potTime = millis();
  lastActivityTime = millis();
  lastDisplayUpdate = millis();

  lastActivityTime = millis();
}

/* ===== LEDS ===== */

void turnOffLed(){
  for(int i = 0; i < NLED; i++){
    digitalWrite(LED[i], LOW);
  }
  delay(10);
}

void redLedFade(){
  // non-blocking fade using millis()
  unsigned long now = millis();
  if(now - lastDisplayUpdate >= 20){ // update brightness every 20ms
    analogWrite(ERR_LED, currInt);
    currInt += fadeAmount;
    if(currInt <= 0){
      currInt = 0;
      fadeAmount = abs(fadeAmount);
    } else if(currInt >= 255){
      currInt = 255;
      fadeAmount = -abs(fadeAmount);
    }
    lastDisplayUpdate = now;
  }
}

/* ===== PRE-GAME AND GAME  ===== */

void preGame() {
  if(!preGameInitialized) {
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Welcome to TOS!");
    lcd.setCursor(0, 1);
    lcd.print("Press B1 to Start");
    preGameInitialized = true;
    scrollTimer = millis();
    preGameStartTime = millis(); // start the 10s countdown
  }

  // optional gentle scrolling
  if(millis() - scrollTimer > 500) {
    lcd.scrollDisplayLeft();
    scrollTimer = millis();
  }
}

void generateSequence() {
  bool used[NRND + 1] = {};
  for(int i = 0; i < NRND; i++) {
    int rnd = random(1, NRND + 1);
    while(used[rnd]) {
      rnd = random(1, NRND + 1);
    }
    seq[i] = rnd;
    used[rnd] = true;
  }
}

// Helper per abilitare/disabilitare gli interrupt (EnableInterrupt library)
void disableAllBtnInterrupts() {
  // se usi la libreria EnableInterrupt, esiste disableInterrupt(pin)
  disableInterrupt(BTN[0]);
  disableInterrupt(BTN[1]);
  disableInterrupt(BTN[2]);
  disableInterrupt(BTN[3]);
}

void enableAllBtnInterrupts() {
  enableInterrupt(BTN[0], int_BTN1, FALLING);
  enableInterrupt(BTN[1], int_BTN2, FALLING);
  enableInterrupt(BTN[2], int_BTN3, FALLING);
  enableInterrupt(BTN[3], int_BTN4, FALLING);
}

// Funzione printSequence aggiornata: disabilita interrupts durante la demo,
// mostra la sequenza, poi pulisce i flag e riattiva gli interrupts prima di
// aprire la finestra di input.
void printSequence() {
  // disabilita interrupt per evitare press accidentali durante demo
  disableAllBtnInterrupts();

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("SEQUENZA:");
  lcd.setCursor(0, 1);
  for(int i = 0; i < NRND; i++){
    lcd.print(seq[i]);
  }

  delay(500);
  for(int i = 0; i < NRND; i++) {
    int idx = seq[i] - 1;
    digitalWrite(LED[idx], HIGH);
    tone(BUZZ, C4 + (seq[i] * 60), 200);
    delay(300);
    digitalWrite(LED[idx], LOW);
    delay(150);
  }

  // prima di abilitare l'input, azzera il buffer di input e i flag di interrupt
  for(int i = 0; i < NRND; i++) seqLED[i] = 0;
  playerInput = 0;

  // pulizia dei flag volatility (nel caso fossero stati settati)
  btn1_press = false;
  btn2_press = false;
  btn3_press = false;
  btn4_press = false;

  // riattiva gli interrupt per i pulsanti: ora sì che registriamo i press volontari
  enableAllBtnInterrupts();

  waitingForInput = true;
  inputTimeOutTimer = millis();
}
void win_lose() {
  if(!waitingForInput || playerInput < NRND) {
    return;
  }

  waitingForInput = false;

  int count = 0;
  for(int i = 0; i < NRND; i++) {
    if(seq[i] == seqLED[i]) count++;
  }

  if(count == NRND) {
    checkWin = true;
  } else {
    checkLose = true;
  }
}

void game(){
  if(!sequenceGenerated){
    turnOffLed();
    generateSequence();
    printSequence();
    sequenceGenerated = true;
  }

  // timeout for input
  if(waitingForInput && (millis() - inputTimeOutTimer > timeLimit)){
    checkLose = true;
    waitingForInput = false;
  }

  win_lose();

  if(checkWin){
    points += 100;
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("GOOD!");
    lcd.setCursor(0, 1);
    lcd.print("Score: " + String(points));
    winSound();

    // reduce timeLimit for next round using reductionFactor (depends on difficulty)
    unsigned long newLimit = (unsigned long)(timeLimit * reductionFactor);
    if(newLimit < MIN_TIME_LIMIT) newLimit = MIN_TIME_LIMIT;
    timeLimit = newLimit;

    // prepare next round
    sequenceGenerated = false;
    checkWin = false;
    playerInput = 0;
    turnOffLed();
    delay(800);
  }

  if(checkLose){
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("GAME OVER");
    lcd.setCursor(0, 1);
    lcd.print("Final Score: " + String(points));
    loseSound();
    digitalWrite(ERR_LED, HIGH);
    delay(2000);
    digitalWrite(ERR_LED, LOW);

    // reset everything and go to pre-game
    gameState = false;
    sequenceGenerated = false;
    checkLose = false;
    playerInput = 0;
    points = 0;
    preGameInitialized = false;
    timeLimit = T1_INITIAL; // reset
    delay(2000);
    turnOffLed();
  }
}

/* ===== STANDBY ===== */

void enterStandby() {
  standbyMode = true;
  preGameInitialized = false;
  lcd.noBacklight();
  lcd.clear();
  digitalWrite(ERR_LED, LOW);

  sleep_enable();
  sleep_cpu();
  sleep_disable();
}

void exitStandby() {
  standbyMode = false;
  preGameInitialized = false;
  lcd.backlight();
  preGameStartTime = millis();
  lastActivityTime = millis();
}

/* ===== BUTTONS ===== */

void handleBtn1() {
  btnBuz();

  if(standbyMode) {
    exitStandby();
    return;
  }

  if(!gameState) {
    // start game
    gameState = true;
    preGameInitialized = false;
    sequenceGenerated = false;
    checkWin = false;
    checkLose = false;
    playerInput = 0;
    turnOffLed();
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Go!");
    lcd.setCursor(0, 1);
    lcd.print("Good luck!");
    preGameSound();
    timeLimit = (unsigned long)(T1_INITIAL * (1.0 - (difficultyLevel - 1) * 0.10)); // ensure initial is according to pot
    if(timeLimit < MIN_TIME_LIMIT) timeLimit = MIN_TIME_LIMIT;
    delay(800);
    lcd.clear();
  } else if(gameState && waitingForInput) {
    seqLED[playerInput] = 1;
    digitalWrite(LED[0], HIGH);
    delay(200);
    digitalWrite(LED[0], LOW);
    delay(80);
    playerInput++;
    inputTimeOutTimer = millis();
  }

  lastActivityTime = millis();
}

void handleBtn2() {
  btnBuz();
  if(gameState && waitingForInput) {
    seqLED[playerInput] = 2;
    digitalWrite(LED[1], HIGH);
    delay(200);
    digitalWrite(LED[1], LOW);
    delay(80);
    playerInput++;
    inputTimeOutTimer = millis();
  }
  lastActivityTime = millis();
}

void handleBtn3() {
  btnBuz();
  if(gameState && waitingForInput) {
    seqLED[playerInput] = 3;
    digitalWrite(LED[2], HIGH);
    delay(200);
    digitalWrite(LED[2], LOW);
    delay(80);
    playerInput++;
    inputTimeOutTimer = millis();
  }
  lastActivityTime = millis();
}

void handleBtn4() {
  btnBuz();
  if(gameState && waitingForInput) {
    seqLED[playerInput] = 4;
    digitalWrite(LED[3], HIGH);
    delay(200);
    digitalWrite(LED[3], LOW);
    delay(80);
    playerInput++;
    inputTimeOutTimer = millis();
  }
  lastActivityTime = millis();
}

/* ===== LOOP ===== */

void loop() {
  // handle interrupts (button debounced by simple check)
  if(btn1_press) {
    btn1_press = false;
    delay(20);
    if(digitalRead(BTN[0]) == LOW) {
      handleBtn1();
    }
  }

  if(btn2_press) {
    btn2_press = false;
    delay(20);
    if(digitalRead(BTN[1]) == LOW) {
      handleBtn2();
    }
  }

  if(btn3_press) {
    btn3_press = false;
    delay(20);
    if(digitalRead(BTN[2]) == LOW) {
      handleBtn3();
    }
  }

  if(btn4_press) {
    btn4_press = false;
    delay(20);
    if(digitalRead(BTN[3]) == LOW) {
      handleBtn4();
    }
  }

  if(standbyMode) {
    delay(50);
    return;
  }

  // PRE-GAME: if we are in pre-game and B1 not pressed within STANDBY (10s), enter deep sleep.
  if(!gameState) {
    // process pot but do NOT reset preGameStartTime (requirement)
    pot();
    redLedFade();
    preGame();
    if(millis() - preGameStartTime > STANDBY) {
      enterStandby();
      return;
    }
  } else {
    // during game: check general inactivity (optionally could implement a different timeout)
    if(millis() - lastActivityTime > 60000) { // e.g. 60s inactivity -> reset to pre-game
      gameState = false;
      preGameInitialized = false;
      sequenceGenerated = false;
      turnOffLed();
    }
  }

  // GAME loop
  if(gameState){
    game();
  }
}
