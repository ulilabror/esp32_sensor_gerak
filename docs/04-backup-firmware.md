# 04 — Backup Firmware Lama

## Kenapa backup dulu?
Proses **Upload (flash)** akan **menimpa seluruh isi flash** ESP32 secara permanen. Jika firmware lama di board penting, cadangkan dulu sebagai file `.bin` agar bisa di-restore.

> Backup menyimpan **binary firmware**, bukan kode sumber. Binary tidak bisa diubah balik menjadi `.ino`/`.cpp`.

## Lokasi backup
`backup binary/backup_esp32.bin`

```powershell
New-Item -ItemType Directory -Force "D:\project\internet of things\deteksi gerak\backup binary"
```

## Perintah backup (read-flash, seluruh 4 MB)
```powershell
conda run -n iot python -m esptool --port COM12 --baud 460800 read-flash 0 ALL "D:\project\internet of things\deteksi gerak\backup binary\backup_esp32.bin"
```

### Catatan baud rate (penting untuk CH340)
- Baud **921600** GAGAL di board ini → `Corrupt data, expected 0x1000 bytes but received ...`.
- Turunkan ke **460800** → berhasil. Jika masih gagal, coba `115200`.

## Hasil
```
Read 4194304 bytes from 0x00000000 in 106.3 seconds (315.6 kbit/s)
```
File `backup_esp32.bin` = **4.194.304 byte (4 MB)** ✅

## Restore (jika perlu) — operasi FLASH, dijalankan MANUAL oleh user
```powershell
conda run -n iot python -m esptool --port COM12 --baud 460800 write-flash 0 "D:\project\internet of things\deteksi gerak\backup binary\backup_esp32.bin"
```
