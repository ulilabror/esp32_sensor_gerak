# Dokumentasi Proyek Deteksi Gerak (ESP32)

Sistem deteksi gerak berbasis **ESP32** + sensor **PIR**, dengan output **buzzer** dan **lampu**. Dokumentasi ini mencatat seluruh proses dari perencanaan hingga perangkat berjalan.

## Ringkasan Proyek

| Item | Nilai |
|---|---|
| Board | ESP32-D0WD-V3 (rev v3.1), DevKit |
| Flash | 4 MB |
| Chip USB | CH340 (wch.cn) |
| Port | COM12 |
| MAC | 28:05:a5:2a:78:c0 |
| Editor | VS Code + PlatformIO IDE |
| Framework | Arduino |
| Tooling esptool | conda env `iot` (Python 3.13), esptool v5.3.0 |

## Pin Mapping

| Pin ESP32 | Fungsi | Mode |
|---|---|---|
| GPIO27 (D27) | Sensor gerak (PIR) | INPUT |
| GPIO26 (D26) | Buzzer | OUTPUT |
| GPIO25 (D25) | Lampu | OUTPUT |

## Daftar Isi

1. [Perencanaan](01-perencanaan.md) — tujuan, keputusan tools, dan rencana awal
2. [Deteksi Perangkat & Driver](02-deteksi-perangkat.md) — cek ESP32 terpasang di USB
3. [Setup Environment (conda + esptool)](03-setup-environment.md)
4. [Backup Firmware Lama](04-backup-firmware.md) — cadangkan sebelum ditimpa
5. [Membuat Proyek PlatformIO](05-proyek-platformio.md) — `platformio.ini` + `main.cpp`
6. [Build & Perbaikan IntelliSense](06-build-intellisense.md)
7. [Upload (Flash) & Serial Monitor](07-upload-monitor.md)
8. [Troubleshooting](08-troubleshooting.md)

## Aturan Penting

> **Setiap operasi flash/upload ke ESP32 dilakukan MANUAL oleh user.** Tooling otomatis hanya menyiapkan perintah & file, build (kompilasi), dan backup (baca) — tidak menekan tombol Upload.

## Struktur Folder

```
deteksi gerak/
├─ platformio.ini              # konfigurasi board & framework
├─ src/
│  └─ main.cpp                 # program deteksi gerak
├─ backup binary/
│  └─ backup_esp32.bin         # cadangan firmware lama (4 MB)
├─ .vscode/
│  └─ c_cpp_properties.json    # includePath IntelliSense (auto-generated)
├─ .pio/                       # hasil build (auto-generated)
└─ docs/                       # dokumentasi ini
```
