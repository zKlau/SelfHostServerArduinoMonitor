#include <LiquidCrystal.h>

const int rs = 12, en = 11, d4 = 5, d5 = 4, d6 = 3, d7 = 2;
const int switchPin = 7;

LiquidCrystal lcd(rs, en, d4, d5, d6, d7);
String line1 = "Ready...", line2 = "";
int switchState = 0;

void setup() {
  Serial.begin(9600);
  lcd.begin(16, 2);
  lcd.print("Waiting for data");
  pinMode(switchPin, INPUT);
}

void loop() {
  switchState = digitalRead(switchPin);
  Serial.println(switchState);
  if (Serial.available()) {
    String data = Serial.readStringUntil('\n');
    if (data.startsWith("L1:")) {
      line1 = data.substring(3);
    } else if (data.startsWith("L2:")) {
      line2 = data.substring(3);
    } else if (data == "CLR") {
      line1 = ""; line2 = "";
    }
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print(switchState);
    //lcd.print(line1.substring(0, 16));
    //lcd.setCursor(0, 1);
    //lcd.print(line2.substring(0, 16));
  }
}
