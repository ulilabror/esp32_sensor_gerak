#include <Arduino.h>

// ----- Pin mapping -----
#define PIN_PIR    27  // D27  input sensor gerak (PIR)
#define PIN_BUZZER 26  // D26  output buzzer
#define PIN_LAMPU  25  // D25  output lampu

void setup() {
  Serial.begin(115200);
  pinMode(PIN_PIR, INPUT);
  pinMode(PIN_BUZZER, OUTPUT);
  pinMode(PIN_LAMPU, OUTPUT);
  digitalWrite(PIN_BUZZER, LOW);
  digitalWrite(PIN_LAMPU, LOW);
  Serial.println("ESP32 deteksi gerak siap");
}

void loop() {
  int gerak = digitalRead(PIN_PIR);
  if (gerak == HIGH) {
    digitalWrite(PIN_BUZZER, HIGH);
    digitalWrite(PIN_LAMPU, HIGH);
    Serial.println("Gerakan terdeteksi! Buzzer + Lampu ON");
  } else {
    digitalWrite(PIN_BUZZER, LOW);
    digitalWrite(PIN_LAMPU, LOW);
    Serial.println("Aman - tidak ada gerakan");
  }
  delay(200);
}
