# 02 — Deteksi Perangkat & Driver

## Tujuan
Memastikan ESP32 sudah terpasang di USB dan dikenali Windows (muncul sebagai port COM), serta driver USB-to-Serial sudah terpasang.

## Cek port COM yang terdeteksi (PowerShell)
```powershell
# daftar port serial
[System.IO.Ports.SerialPort]::GetPortNames()

# detail perangkat (cari CP210x / CH340 / dsb.)
Get-CimInstance Win32_PnPEntity |
  Where-Object { $_.Name -match "COM\d+" } |
  Select-Object Name, Status, Manufacturer | Format-Table -AutoSize
```

## Hasil pada proyek ini
```
USB-SERIAL CH340 (COM12)   Status: OK   Manufacturer: wch.cn
```
- **Port ESP32: COM12**
- **Chip USB: CH340** → driver sudah terpasang (Status OK).
- Kabel USB = **kabel data** (terbukti karena board terdeteksi sebagai serial device).

> Port lain (Bluetooth/Realtek) bukan ESP32 — diabaikan.

## Jenis chip USB & drivernya
| Chip di board | Driver |
|---|---|
| CP2102 | Silicon Labs CP210x Universal Windows Driver |
| CH340 / CH9102 | WCH (wch.cn / wch-ic.com) |

Jika port COM **tidak muncul**, kemungkinan:
1. Driver USB-to-Serial belum terpasang.
2. Kabel USB charge-only (tanpa jalur data).
3. Kabel/port USB bermasalah.

Cek di **Device Manager → Ports (COM & LPT)** setelah colok board.
