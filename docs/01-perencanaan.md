# 01 — Perencanaan

## Konteks
Proyek **deteksi gerak** (IoT) dimulai dari folder kosong di `D:\project\internet of things\deteksi gerak`. Tujuan awal: menyiapkan lingkungan pengembangan agar **VS Code bisa terhubung ke ESP32 lewat USB dan meng-upload program**, lalu lanjut ke kode deteksi gerak.

## Pertanyaan & Keputusan Awal

Beberapa hal diklarifikasi sebelum mulai, karena istilah "Visual Studio" bisa mengarah ke tools yang berbeda:

| Pertanyaan | Keputusan |
|---|---|
| Editor mana? | **VS Code** (Visual Studio Code) + ekstensi PlatformIO |
| Framework? | **Arduino** (setup/loop, banyak library, cocok untuk PIR) |
| Tujuan tahap awal? | Setup koneksi & upload (lalu berkembang ke kode deteksi gerak) |
| Backup firmware lama? | **Ya** — cadangkan dulu sebelum ditimpa |
| Tooling esptool? | conda env `iot` (Python 3.13) |
| Aturan flash? | **Setiap flash/upload manual oleh user** |

## Kenapa PlatformIO (bukan Arduino IDE / ekstensi Arduino lama)?
- Otomatis mengunduh toolchain ESP32, mengelola board & library.
- Paling andal untuk framework Arduino di dalam VS Code.
- Lebih stabil dibanding ekstensi "Arduino" lama yang sudah deprecated.

## Rencana Langkah (high-level)
1. Deteksi apakah ESP32 sudah terpasang & dikenali Windows (port COM, driver).
2. Siapkan environment esptool (conda `iot` + esptool).
3. **Backup firmware lama** ke `backup binary/backup_esp32.bin`.
4. Buat proyek PlatformIO: `platformio.ini` + `src/main.cpp` (kode deteksi gerak).
5. Build (kompilasi) untuk mengunduh framework & verifikasi kode + perbaiki IntelliSense.
6. **Upload (flash) — manual oleh user** lalu pantau via Serial Monitor.

## Catatan: Backup hanya menyimpan binary
Yang bisa dicadangkan adalah **firmware binary** (`.bin`) untuk restore — **bukan kode sumber asli** (`.ino`/`.cpp`). Kompilasi bersifat satu arah; binary tidak bisa dikembalikan menjadi kode sumber yang bisa dibaca/diedit.
