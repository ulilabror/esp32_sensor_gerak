# 10 — Logging Deteksi ke Google Spreadsheet + Catatan HIGH/LOW vs Analog

## Pipeline
```
ESP32 (mode client, WiFi)
   │  tiap gerakan baru (edge LOW→HIGH)
   ▼  HTTPS GET  ?ket=Gerakan+terdeteksi
Web App Google Apps Script  (doGet)
   │  appendRow([Waktu, Keterangan])
   ▼
Google Spreadsheet  (sheet "Log")
```

## Sisi ESP32 (`src/main.cpp`)
- Fungsi `kirimKeSheet()` dipanggil **sekali per event** deteksi (bukan tiap loop), supaya sheet tidak banjir.
- Pakai `WiFiClientSecure` + `client.setInsecure()` (Apps Script HTTPS) dan `setFollowRedirects(HTTPC_STRICT_FOLLOW_REDIRECTS)` karena `script.google.com` redirect ke `script.googleusercontent.com`.
- Selama `SCRIPT_URL` masih `"GANTI_DENGAN_URL_WEB_APP"`, pengiriman dilewati (log: `[Sheet] SCRIPT_URL belum diisi`). Isi URL dulu agar aktif.

## Sisi Google (ringkas)
Detail lengkap di `google apps script/README.md`. Inti:
1. Buat Spreadsheet → salin **ID** dari URL.
2. **Extensions → Apps Script**, tempel `Code.gs`, isi `SPREADSHEET_ID`.
3. **Deploy → Web app** → *Execute as: Me*, *Who has access: Anyone* → salin URL `/exec`.
4. Tempel URL ke `#define SCRIPT_URL` di `main.cpp` → Build → Upload (manual).

## Hasil di Spreadsheet
| Waktu | Keterangan |
|---|---|
| 02/06/2026 14:03:11 | Gerakan terdeteksi |
| 02/06/2026 14:05:48 | Gerakan terdeteksi |

---

## Jawaban: "apakah ada nilai selain HIGH/LOW?"
**Ya — tergantung cara membaca pin.**

| Fungsi | Rentang nilai | Untuk apa | Pin ESP32 |
|---|---|---|---|
| `digitalRead()` | **HIGH (1) / LOW (0)** saja | sensor digital (PIR, tombol, DO modul) | semua GPIO input |
| `analogRead()` | **0 – 4095** (ADC 12-bit, 0–3.3 V) | sensor analog (LDR, potensiometer, getaran SW-420 pin AO) | **ADC1: GPIO32–39** (aman dgn WiFi) |
| `touchRead()` | nilai kapasitansi (mis. 0–100) | sensor sentuh kapasitif | pin Touch T0–T9 |

- **PIR HC-SR501** outputnya **digital** → di proyek ini hanya HIGH/LOW. Tidak ada "intensitas gerakan".
- Kalau mau nilai bertingkat (mis. **kuat-lemahnya getaran**), perlu **sensor analog** + `analogRead()`. Contoh: sensor getaran **SW-420** pin **AO** dibaca `analogRead(34)`.
- **Penting:** untuk analog, pakai **ADC1 (GPIO32–39)**. **ADC2 bentrok dengan WiFi** — `analogRead` di ADC2 bisa gagal saat WiFi aktif.

### Contoh kecil baca analog (referensi, tidak dipakai sekarang)
```cpp
int nilai = analogRead(34);          // 0..4095
float volt = nilai * 3.3 / 4095.0;   // konversi ke volt
Serial.printf("ADC=%d (%.2f V)\n", nilai, volt);
```
