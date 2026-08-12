#include <LiquidCrystal.h>

const int rs = 12, en = 11, d4 = 5, d5 = 4, d6 = 3, d7 = 2;
LiquidCrystal lcd(rs, en, d4, d5, d6, d7);

const int TRIG1 = 6;
const int ECHO1 = 7;
const int TRIG2 = 8;
const int ECHO2 = 9;
const int SPEAKER_PIN = 10;
const int DETECT_DIST = 20;
const float SENSOR_DISTANCE = 0.15; // meters between sensors
const unsigned long TIMEOUT_MS = 5000; 

unsigned long time1 = 0;
bool firstDetected = false;


void homeScreen() {
    lcd.clear();

    lcd.setCursor(3, 0);
    lcd.print("Watch out!");

    lcd.setCursor(1, 1);
    lcd.print("Speed camera");
}

void setup() {
  pinMode(TRIG1, OUTPUT);
  pinMode(ECHO1, INPUT);
  pinMode(TRIG2, OUTPUT);
  pinMode(ECHO2, INPUT);
  pinMode(SPEAKER_PIN, OUTPUT);
  Serial.begin(9600);
  
  lcd.begin(16, 2);
 homeScreen();
}

long readDistance(int trig, int echo) {
  digitalWrite(trig, LOW);
  delayMicroseconds(2);
  digitalWrite(trig, HIGH);
  delayMicroseconds(10);
  digitalWrite(trig, LOW);
  long duration = pulseIn(echo, HIGH, 30000);
  if (duration == 0) return -1; 
  long distance = duration * 0.034 / 2;
  return distance;
}

void loop() {
  long d1 = readDistance(TRIG1, ECHO1);
  long d2 = readDistance(TRIG2, ECHO2);

  Serial.print("D1: "); Serial.print(d1);
  Serial.print("  D2: "); Serial.println(d2);

  // Timeout: reset if sensor2 never triggered in time
  if (firstDetected && (millis() - time1 > TIMEOUT_MS)) {
    Serial.println("Timeout - reset");
    firstDetected = false;
  }

  // Sensor 1 triggered
  if (d1 > 0 && d1 < DETECT_DIST && !firstDetected) {
    time1 = millis();
    firstDetected = true;
    Serial.println("Sensor 1 Triggered");
  }
  // Sensor 2 triggered
  if (d2 > 0 && d2 < DETECT_DIST && firstDetected) {
    unsigned long deltaTime = millis() - time1;

    if (deltaTime > 30) { // ignore false triggers under 30ms
      float timeSeconds = deltaTime / 1000.0;
      float speed = SENSOR_DISTANCE / timeSeconds;

      Serial.print("Speed = ");
      Serial.print(speed);
      Serial.print(" m/s  |  DeltaTime = ");
      Serial.print(deltaTime);
      Serial.println(" ms");

      // Adjust threshold based on your SENSOR_DISTANCE
      // 0.08m in <200ms = faster than 0.4 m/s
      if (speed > 0.5) { // <-- tune this value!
        lcd.clear();
        lcd.setCursor(3, 0);
        lcd.print("HIGH SPEED");
        tone(SPEAKER_PIN, 5000);
        delay(3000);
        homeScreen();
        Serial.println("FAST OBJECT!");
        tone(SPEAKER_PIN, 5000);
        delay(500);
        noTone(SPEAKER_PIN);
      } else {
        lcd.clear();
        lcd.setCursor(3, 0);
        lcd.print("NORMAL SPEED");
        delay(3000);
        homeScreen();
        Serial.println("Normal Speed");
      }
    }
    firstDetected = false;
  }

  delay(10); // much shorter delay for better responsiveness
}
