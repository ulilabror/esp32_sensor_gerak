# 06 — Build & Perbaikan IntelliSense

## Build (kompilasi) — boleh otomatis, tidak menyentuh device
Build pertama mengunduh **platform espressif32 + framework Arduino-ESP32 + toolchain xtensa** (ratusan MB) ke `~/.platformio`.

### Lewat tombol VS Code
Toolbar PlatformIO bawah → ikon **✓ (centang)** = Build. Atau `Ctrl+Alt+B`.

### Lewat terminal
```powershell
& "C:\Users\mulil abror\.platformio\penv\Scripts\platformio.exe" run
```

### Hasil pada proyek ini
```
RAM:   [=         ]   6.6% (used 21464 bytes from 327680 bytes)
Flash: [==        ]  20.5% (used 269337 bytes from 1310720 bytes)
========================= [SUCCESS] Took 49.43 seconds =========================
```

## Masalah IntelliSense: `could not open source file "Arduino.h"`

### Gejala
Garis merah di `#include <Arduino.h>` dengan pesan dari ekstensi **Microsoft C/C++**:
```
could not open source file "Arduino.h" (no directories in search list)
#include errors detected. Please update your includePath.
```

### Penyebab
Ini **BUKAN bug kode**. Ekstensi Microsoft C/C++ belum tahu lokasi header Arduino karena:
1. Framework belum terunduh (selesai setelah Build pertama), dan
2. File konfigurasi includePath `.vscode/c_cpp_properties.json` belum dibuat.

### Solusi
1. **Build sekali** (unduh framework) — lihat di atas.
2. **Generate konfigurasi IntelliSense**:
```powershell
& "C:\Users\mulil abror\.platformio\penv\Scripts\platformio.exe" project init --ide vscode
```
Ini membuat `.vscode/c_cpp_properties.json` dengan includePath yang benar.

### Hasil
Setelah kedua langkah, diagnostics `main.cpp` menjadi kosong (`[]`) — garis merah hilang. ✅

> Alternatif lewat VS Code: Command Palette → **PlatformIO: Rebuild IntelliSense Index**.
