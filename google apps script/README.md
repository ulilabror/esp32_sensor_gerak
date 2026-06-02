# Google Apps Script — Logging Deteksi Gerak ke Spreadsheet

Folder ini berisi kode **Web App** yang menerima kiriman dari ESP32 setiap kali ada gerakan, lalu menuliskannya ke **Google Spreadsheet** (kolom `Waktu` & `Keterangan`).

```
ESP32 (WiFi)  --HTTPS GET-->  Web App Apps Script  --appendRow-->  Google Spreadsheet
```

## Langkah deploy (sekali saja)

### 1. Buat Spreadsheet
1. Buka <https://sheets.google.com> → **Blank / Kosong**.
2. Beri nama, mis. `Log Deteksi Gerak`.
3. Salin **ID** dari URL-nya:
   `https://docs.google.com/spreadsheets/d/`**`<ID di sini>`**`/edit`

### 2. Buat Apps Script
1. Di Spreadsheet itu: menu **Extensions → Apps Script**.
2. Hapus isi `Code.gs` bawaan, **tempel** seluruh isi `Code.gs` dari folder ini.
3. Ganti `GANTI_DENGAN_ID_SPREADSHEET` dengan ID dari langkah 1.
4. **Save** (ikon disket).

### 3. Deploy sebagai Web App
1. Tombol **Deploy → New deployment**.
2. Ikon roda gigi → pilih **Web app**.
3. Isi:
   - **Description**: `esp32 deteksi gerak`
   - **Execute as**: **Me** (akun Anda)
   - **Who has access**: **Anyone** *(wajib — supaya ESP32 tanpa login bisa kirim)*
4. **Deploy** → izinkan (Authorize access) → pilih akun → *Advanced* → *Go to (unsafe)* → **Allow**.
5. Salin **Web app URL** (akhiran **`/exec`**).

### 4. Tempel URL ke firmware ESP32
Buka `src/main.cpp`, cari baris:
```cpp
#define SCRIPT_URL "GANTI_DENGAN_URL_WEB_APP"
```
Ganti dengan URL `/exec` tadi, contoh:
```cpp
#define SCRIPT_URL "https://script.google.com/macros/s/AKfyc.../exec"
```
Lalu **Build** ulang dan **Upload** (flash manual).

## Uji cepat (tanpa ESP32)
Tempel URL `/exec` di browser dan tambahkan parameter:
```
https://script.google.com/macros/s/AKfyc.../exec?ket=Tes+dari+browser
```
Jika muncul `OK` dan baris baru masuk ke Sheet → Web App berfungsi.

## Catatan penting
- **Setiap kali mengubah `Code.gs`**, lakukan **Deploy → Manage deployments → Edit (pensil) → Version: New version → Deploy**. URL `/exec` tetap sama; kalau buat *New deployment* URL-nya berubah dan harus diperbarui di `main.cpp`.
- Apps Script memakai **HTTPS** dan **redirect** (`script.google.com` → `script.googleusercontent.com`). Firmware sudah menanganinya: `client.setInsecure()` + `setFollowRedirects(HTTPC_STRICT_FOLLOW_REDIRECTS)`.
- Kolom `Waktu` memakai zona waktu Spreadsheet. Atur via **File → Settings → Time zone** (mis. `(GMT+07:00) Jakarta`).
