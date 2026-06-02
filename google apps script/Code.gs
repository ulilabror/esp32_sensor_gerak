/**
 * Web App Google Apps Script - penerima log dari ESP32 Deteksi Gerak.
 * Tiap ESP32 mendeteksi gerakan, ia memanggil URL Web App ini (HTTP GET),
 * dan script menambahkan 1 baris [Waktu, Keterangan] ke Google Spreadsheet.
 *
 * Cara pakai singkat (detail di README.md):
 *  1. Buat Google Spreadsheet baru, salin ID dari URL-nya.
 *  2. Tempel ID ke konstanta SPREADSHEET_ID di bawah.
 *  3. Deploy: New deployment -> Web app -> Execute as: Me, Who has access: Anyone.
 *  4. Salin URL akhiran /exec, tempel ke #define SCRIPT_URL di src/main.cpp.
 */

const SPREADSHEET_ID = 'GANTI_DENGAN_ID_SPREADSHEET'; // dari URL: /d/<ID>/edit
const NAMA_SHEET     = 'Log';

function doGet(e)  { return tulis(e); }
function doPost(e) { return tulis(e); }

function tulis(e) {
  const lock = LockService.getScriptLock();
  lock.waitLock(5000); // hindari tulis bertabrakan jika banyak permintaan
  try {
    const ss = SpreadsheetApp.openById(SPREADSHEET_ID);
    let sh = ss.getSheetByName(NAMA_SHEET);
    if (!sh) {
      sh = ss.insertSheet(NAMA_SHEET);
      sh.appendRow(['Waktu', 'Keterangan']);
    }
    const ket = (e && e.parameter && e.parameter.ket)
      ? e.parameter.ket
      : 'Gerakan terdeteksi';
    sh.appendRow([new Date(), ket]);
    return ContentService.createTextOutput('OK');
  } catch (err) {
    return ContentService.createTextOutput('ERROR: ' + err);
  } finally {
    lock.releaseLock();
  }
}
