# 03 — Setup Environment (conda + esptool)

## Tujuan
Menyiapkan `esptool` (alat baca/tulis flash ESP32) di environment Python terpisah agar rapi.

## 1. Buat conda environment `iot` (Python 3.13)
```powershell
conda create -n iot python=3.13 -y
```
Aktivasi (opsional, untuk terminal interaktif):
```powershell
conda activate iot
```

## 2. Install esptool
```powershell
conda run -n iot python -m pip install esptool
```
Versi yang terpasang pada proyek ini: **esptool v5.3.0**.

> Catatan versi: esptool **v5** memakai subcommand dengan tanda hubung (`flash-id`, `read-flash`, `write-flash`). Versi lama (v4) memakai underscore (`flash_id`, `read_flash`).

## 3. Verifikasi
```powershell
conda run -n iot python -m esptool version
# -> esptool v5.3.0
```

## Deteksi chip & ukuran flash (operasi baca, aman)
```powershell
conda run -n iot python -m esptool --port COM12 flash-id
```
Hasil pada proyek ini:
```
Chip type:          ESP32-D0WD-V3 (revision v3.1)
Features:           Wi-Fi, BT, Dual Core + LP Core, 240MHz
MAC:                28:05:a5:2a:78:c0
Detected flash size: 4MB
```

> Folder env conda sebaiknya tidak mengandung spasi. Di sini env berada di `C:\Users\mulil abror\.conda\envs\iot` (ada spasi pada username) — muncul WARNING dari conda tapi tetap berfungsi normal.
