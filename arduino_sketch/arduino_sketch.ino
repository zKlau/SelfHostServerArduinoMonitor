#include <LiquidCrystal.h>

const int rs = 12, en = 11, d4 = 5, d5 = 4, d6 = 3, d7 = 2;
const int potPin = 6;
const int ledPin = 13;
int potVal = 0;

LiquidCrystal lcd(rs, en, d4, d5, d6, d7);
String line1_L1 = "Ready...", line2_L1 = "";
String line1_L2 = "Ready...", line2_L2 = "";

String getFirstPart(String data) {
  int pipePos = data.indexOf('|');
  if (pipePos == -1) {
    return data;
  }
  return data.substring(0, pipePos);
}

String getSecondPart(String data) {
  int pipePos = data.indexOf('|');
  if (pipePos == -1) {
    return "";
  }
  return data.substring(pipePos + 1);
}

void setup() {
  Serial.begin(9600);
  lcd.begin(16, 2);
  lcd.print("Waiting for data");
  pinMode(potPin, INPUT);

  pinMode(ledPin, OUTPUT);
  digitalWrite(ledPin, LOW);
}

void loop() {
  potVal = digitalRead(potPin);

  if (Serial.available()) {
    String data = Serial.readStringUntil('\n');
    
    if (data.startsWith("L1:")) {
      String message = data.substring(3);
      line1_L1 = getFirstPart(message);
      line2_L1 = getSecondPart(message);
    } 
    else if (data.startsWith("L2:")) {
      String message = data.substring(3);
      line1_L2 = getFirstPart(message);
      line2_L2 = getSecondPart(message);
    } 
    else if (data == "CLR") {
      line1_L1 = ""; 
      line2_L1 = "";
      line1_L2 = ""; 
      line2_L2 = "";
    }
  }
  
  String displayLine1, displayLine2;
  if (potVal == 1) {
    displayLine1 = line1_L1;
    displayLine2 = line2_L1;
  } else {
    displayLine1 = line1_L2;
    displayLine2 = line2_L2;
  }
  
  float load = line1_L2.substring(5).toFloat();
  if (load >= 1.0) {
    digitalWrite(ledPin, HIGH);
  } else {
    digitalWrite(ledPin, LOW);
  }
  
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print(displayLine1.substring(0, 16));
  lcd.setCursor(0, 1);
  lcd.print(displayLine2.substring(0, 16));
  
  delay(100);
}
