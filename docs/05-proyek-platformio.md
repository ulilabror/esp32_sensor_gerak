# 05 — Membuat Proyek PlatformIO

## Struktur minimal
```
deteksi gerak/
├─ platformio.ini
└─ src/
   └─ main.cpp
```

## platformio.ini
```ini
[env:esp32dev]
platform = espressif32
board = esp32dev
framework = arduino
monitor_speed = 115200
upload_port = COM12
monitor_port = COM12
```
- `board = esp32dev` → ESP32 DevKit (DOIT/WROOM-32).
- `upload_port` / `monitor_port` dikunci ke **COM12** agar tidak salah port. Hapus baris ini bila ingin auto-detect.

## src/main.cpp — Program Deteksi Gerak
```cpp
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
```

## Cara kerja
1. Baca pin PIR (GPIO27) tiap 200 ms.
2. Jika PIR `HIGH` (ada gerakan) → buzzer (GPIO26) & lampu (GPIO25) **ON** + kirim log serial.
3. Jika `LOW` → kedua output **OFF**.

## Catatan hardware
- Jika buzzer/lampu lewat **modul relay aktif-LOW**, logika `HIGH`/`LOW` perlu dibalik.
- Sensor **PIR HC-SR501** punya 2 potensiometer: atur **sensitivitas** dan **durasi tahan** output. Saat awal nyala, PIR butuh ±30–60 detik kalibrasi.
