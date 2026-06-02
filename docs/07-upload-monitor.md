# 07 — Upload (Flash) & Serial Monitor

> **ATURAN:** Upload/flash dilakukan **MANUAL oleh user**.

## Upload (Flash)

### Cara A — Tombol VS Code (paling mudah)
Toolbar PlatformIO bawah:

| Ikon | Fungsi |
|---|---|
| ✓ | Build (kompilasi) |
| **→** | **Upload (FLASH)** |
| 🔌 | Serial Monitor |

Klik **→ (panah kanan)** = Upload. Atau `Ctrl+Alt+U`, atau Command Palette → **PlatformIO: Upload**.

### Cara B — Terminal
```powershell
& "C:\Users\mulil abror\.platformio\penv\Scripts\platformio.exe" run --target upload
```

### Jika berhenti di `Connecting......____`
Umum pada board CH340. Saat tulisan `Connecting...` muncul:
1. **Tahan tombol `BOOT`** (kadang `IO0`/`FLASH`) di ESP32.
2. Tahan sampai `Writing...` mulai jalan, lalu lepas.
3. Sebagian board: tahan `BOOT` → tekan sekejap `EN`/`RST` → lepas `EN` → lepas `BOOT`.

### Tanda berhasil
```
Writing at 0x... (100 %)
Hash of data verified.
Leaving...
Hard resetting via RTS pin...
========================= [SUCCESS] =========================
```

## Serial Monitor

### Buka
- Ikon **🔌** di toolbar, atau `Ctrl+Alt+S`, atau Command Palette → **PlatformIO: Serial Monitor**.
- Baud **115200** (otomatis dari `platformio.ini`).

### Output yang diharapkan
```
ESP32 deteksi gerak siap
Aman - tidak ada gerakan
Aman - tidak ada gerakan
Gerakan terdeteksi! Buzzer + Lampu ON      <- saat ada gerakan di depan PIR
```

## ⚠️ Port bentrok (COM12 dipakai satu program saja)
- **Tutup Serial Monitor sebelum Upload**, dan sebaliknya.
- Jika tidak: muncul error `could not open port / Access is denied`.
