#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

const int flexPin = A0;
const int buzzerPin = 8;

int count = 0;
int target = 10;

int bendThreshold = 180;
int releaseThreshold = 100;

bool bent = false;

void setup() {
  lcd.begin();
  lcd.backlight();

  pinMode(buzzerPin, OUTPUT);

  lcd.setCursor(0, 0);
  lcd.print("Rehab Glove");
  delay(2000);

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Count: 0");
}

void loop() {

  int sensorValue = analogRead(flexPin);

  // Detect bend
  if (sensorValue > bendThreshold && !bent) {
    bent = true;
  }

  // Detect release -> count once
  if (sensorValue < releaseThreshold && bent) {
    bent = false;
    count++;

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Count: ");
    lcd.print(count);
  }

  // Target reached
  if (count >= target) {

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Target Done!");

    digitalWrite(buzzerPin, HIGH);
    delay(1000);
    digitalWrite(buzzerPin, LOW);

    delay(3000);

    count = 0;

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Count: 0");
  }

  delay(20);
}
