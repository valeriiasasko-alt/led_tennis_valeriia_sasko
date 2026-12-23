#include <SPI.h>

const int LATCH_PIN = 10;

int scoreA = 0;
int scoreB = 0;
int rally = 0;
int maxRally = 0;

bool oldDir = false;
bool oldRun = false;
bool oldRst = false;
unsigned long lastPrintTime = 0;

byte readChip() {
  digitalWrite(LATCH_PIN, LOW);
  delayMicroseconds(5);
  digitalWrite(LATCH_PIN, HIGH);
  return SPI.transfer(0);
}

void setup() {
  Serial.begin(115200);
  pinMode(LATCH_PIN, OUTPUT);
  digitalWrite(LATCH_PIN, HIGH);

  SPI.begin();
  SPI.setDataMode(SPI_MODE2);

  byte startData = readChip();
  oldDir = bitRead(startData, 0);
  oldRun = bitRead(startData, 1);
  oldRst = bitRead(startData, 4);
}

void loop() {
  byte data = readChip();

  bool dir    = bitRead(data, 0);
  bool run    = bitRead(data, 1);
  bool missA  = bitRead(data, 2);
  bool missB  = bitRead(data, 3);
  bool btnRst = bitRead(data, 4);

  int q = (data >> 5) & 7;
  int ballPos = dir ? (7 - q) : q;

  if (btnRst && !oldRst) {
    scoreA = 0;
    scoreB = 0;
    rally = 0;
    maxRally = 0;
  }

  if (run && oldRun && dir != oldDir) {
    rally++;
    if (rally > maxRally) {
      maxRally = rally;
    }
  }

  if (!run && oldRun) {
    if (missB) {
      scoreA++;
    } else if (missA) {
      scoreB++;
    }
    rally = 0;
  }

  oldDir = dir;
  oldRun = run;
  oldRst = btnRst;

  if (millis() - lastPrintTime >= 200) {
    lastPrintTime = millis();
    Serial.print("BallPos:");
    Serial.print(ballPos);
    Serial.print(" Rally:");
    Serial.print(rally);
    Serial.print(" MaxRally:");
    Serial.print(maxRally);
    Serial.print(" ScoreA:");
    Serial.print(scoreA);
    Serial.print(" ScoreB:");
    Serial.println(scoreB);
  }

  delay(500);
}