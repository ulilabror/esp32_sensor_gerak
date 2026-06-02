# 09 — Koneksi WiFi via Captive Portal (Hotspot → Client)

Mulai Fase 2, ESP32 tidak lagi menyimpan SSID/password WiFi di dalam kode. Kredensial diisi lewat **halaman web** dari HP, lalu disimpan permanen di flash (NVS).

## Alur kerja

```
        ┌─ ada kredensial tersimpan? ─┐
 BOOT ──┤                             ├─ ya → coba konek (client/STA)
        └─────────────────────────────┘            │
                                                    ├─ sukses → MODE NORMAL (deteksi aktif)
                                                    └─ gagal  ↓
                                       belum ada / gagal → MODE SETUP (hotspot)
```

### MODE SETUP (hotspot)
1. ESP32 jadi access point: SSID **`ESP32-DeteksiGerak`**, password **`12345678`**.
2. Di HP: **Settings → WiFi** → sambung ke `ESP32-DeteksiGerak`.
3. Notifikasi "Sign in to network" muncul otomatis (captive portal), atau buka browser ke **`http://192.168.4.1`**.
4. Halaman tampil: **dropdown daftar WiFi** (hasil scan) + kolom **password**.
5. Pilih WiFi rumah → isi password → **Simpan & Sambungkan**.
6. ESP32 menyimpan kredensial lalu **restart**.

### MODE NORMAL (client)
- Setelah restart, ESP32 konek ke WiFi yang dipilih. Serial Monitor menampilkan IP, mis:
```
=== MODE NORMAL (Client) ===
Tersambung. IP: 192.168.1.42
```
- Deteksi gerak aktif. Hotspot `ESP32-DeteksiGerak` hilang.

## Ganti WiFi / reset kredensial
- **Lewat web**: saat mode setup, klik tautan **"Hapus WiFi tersimpan"** (atau buka `/reset`).
- Jika ESP32 sudah jadi client dan WiFi rumah hilang/ganti password → otomatis gagal konek saat boot → kembali ke MODE SETUP (hotspot muncul lagi).

## Teknis (yang dipakai di `main.cpp`)
| Komponen | Pustaka | Fungsi |
|---|---|---|
| Simpan kredensial | `Preferences.h` | namespace `"wifi"`, key `ssid` & `pass` di NVS |
| Hotspot | `WiFi.h` | `WiFi.softAP(AP_SSID, AP_PASS)` |
| Captive portal | `DNSServer.h` | semua domain diarahkan ke `192.168.4.1` |
| Halaman web | `WebServer.h` | `GET /` (form), `POST /save`, `GET /reset` |

> Semua pustaka **bawaan core arduino-esp32** — tidak perlu `lib_deps` tambahan di `platformio.ini`.

## Catatan
- Password hotspot **wajib ≥ 8 karakter** (syarat WPA2). `12345678` memenuhi.
- Saat mode setup, deteksi gerak **nonaktif** (buzzer/lampu mati) — fokus melayani portal.
- HP kadang otomatis pindah ke data seluler karena hotspot ESP32 "tidak ada internet". Pilih **"tetap sambung"** bila ditanya.
