#include <Wire.h>
#include <Adafruit_RGBLCDShield.h>

Adafruit_RGBLCDShield lcd = Adafruit_RGBLCDShield();

#define RED   0x1
#define GREEN 0x2
#define WHITE 0x7


// a b c d e f g
const int segPins[7] = {8,2,4,5,6,7,3};

const bool COMMON_ANODE = false;

const byte digits[10][7] = {
  {1,1,1,1,1,1,0}, // 0
  {0,1,1,0,0,0,0}, // 1
  {1,1,0,1,1,0,1}, // 2
  {1,1,1,1,0,0,1}, // 3
  {0,1,1,0,0,1,1}, // 4
  {1,0,1,1,0,1,1}, // 5
  {1,0,1,1,1,1,1}, // 6
  {1,1,1,0,0,0,0}, // 7
  {1,1,1,1,1,1,1}, // 8
  {1,1,1,1,0,1,1}  // 9
};

String msg = "";
String lastMsg = "";

int scrollIndex = 0;
unsigned long lastScrollTime = 0;
const unsigned long scrollDelay = 350;

void showDigit(int d) {
  if (d < 0) d = 0;
  if (d > 9) d = 9;

  for (int i = 0; i < 7; i++) {
    int v = digits[d][i];
    if (COMMON_ANODE) v = !v;
    digitalWrite(segPins[i], v);
  }
}

void setup() {
  Serial.begin(9600);

  lcd.begin(16, 2);
  lcd.setBacklight(WHITE);
  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print("STATUS:");

  for (int i = 0; i < 7; i++) {
    pinMode(segPins[i], OUTPUT);
    digitalWrite(segPins[i], COMMON_ANODE ? HIGH : LOW);
  }

  showDigit(0);
}

void loop() {
  if (Serial.available()) {
    String line = Serial.readStringUntil('\n');
    line.trim();

    int sep = line.lastIndexOf('|');
    int persoane = 0;

    if (sep >= 0) {
      msg = line.substring(0, sep);
      persoane = line.substring(sep + 1).toInt();
    } else {
      msg = line;
    }

    showDigit(persoane);

    if (msg != lastMsg) {
      lastMsg = msg;
      scrollIndex = 0;
      lastScrollTime = millis();

      if (msg.indexOf("Hello") >= 0) {
        lcd.setBacklight(GREEN);
      } else {
        lcd.setBacklight(RED);
      }

      lcd.setCursor(0, 0);
      lcd.print("STATUS:         ");

      lcd.setCursor(0, 1);
      lcd.print("                ");
    }
  }

  if (msg.length() <= 16) {
    lcd.setCursor(0, 1);
    lcd.print(msg);
    lcd.print("                ");
  } else {
    if (millis() - lastScrollTime >= scrollDelay) {
      lastScrollTime = millis();
      lcd.setCursor(0, 1);
      lcd.print(msg.substring(scrollIndex, scrollIndex + 16));
      scrollIndex++;
      if (scrollIndex > msg.length() - 16) scrollIndex = 0;
    }
  }
}
