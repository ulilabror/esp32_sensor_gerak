# 08 — Troubleshooting

## Port COM tidak muncul
- Driver USB-to-Serial belum terpasang (CP210x / CH340). Pasang sesuai chip board.
- Kabel USB charge-only (tanpa data) → ganti kabel data.
- Coba port USB lain / cek di Device Manager → Ports (COM & LPT).

## Upload macet di `Connecting......____`
- Tahan tombol **BOOT** saat `Connecting...` muncul (lihat dok 07).
- Tutup Serial Monitor / aplikasi lain yang memakai COM12.
- Turunkan `upload_speed` di `platformio.ini`, mis. `upload_speed = 115200`.

## `could not open port 'COM12': Access is denied`
- Port sedang dipakai program lain (Serial Monitor, Arduino IDE, dll). Tutup dulu.

## `read-flash`/backup error `Corrupt data, expected 0x1000 bytes...`
- Baud terlalu tinggi untuk CH340. Turunkan: `--baud 460800` atau `--baud 115200`.

## IntelliSense merah `could not open source file "Arduino.h"`
- Bukan bug kode. Build sekali + `pio project init --ide vscode`. Lihat dok 06.

## esptool: `read_flash` tidak dikenal (esptool v5)
- esptool v5 pakai tanda hubung: `read-flash`, `write-flash`, `flash-id` (bukan underscore).

## Buzzer/lampu logikanya terbalik
- Jika pakai modul relay aktif-LOW, balik `HIGH`/`LOW` pada `digitalWrite` di `main.cpp`.

## PIR selalu/awalnya HIGH
- HC-SR501 butuh kalibrasi ±30–60 detik setelah power-on.
- Atur potensiometer sensitivitas & durasi tahan output.
- Pastikan jumper mode (H = retrigger, L = single trigger) sesuai kebutuhan.

## Referensi cepat perintah
```powershell
# deteksi chip + flash size
conda run -n iot python -m esptool --port COM12 flash-id

# backup firmware (read)
conda run -n iot python -m esptool --port COM12 --baud 460800 read-flash 0 ALL "backup binary\backup_esp32.bin"

# build
& "C:\Users\mulil abror\.platformio\penv\Scripts\platformio.exe" run

# generate IntelliSense config
& "C:\Users\mulil abror\.platformio\penv\Scripts\platformio.exe" project init --ide vscode

# upload (MANUAL oleh user)
& "C:\Users\mulil abror\.platformio\penv\Scripts\platformio.exe" run --target upload
```
