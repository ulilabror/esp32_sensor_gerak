#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include <DNSServer.h>
#include <Preferences.h>
#include <HTTPClient.h>
#include <WiFiClientSecure.h>

// ===================== Pin mapping =====================
#define PIN_PIR    27  // D27  input sensor gerak (PIR HC-SR501)
#define PIN_BUZZER 26  // D26  output buzzer
#define PIN_LAMPU  25  // D25  output lampu

// ===================== Pengaturan =====================
#define HOLD_MS         5000UL                 // buzzer & lampu ON 5 detik tiap deteksi
#define AP_SSID         "ESP32-DeteksiGerak"   // nama hotspot saat mode setup
#define AP_PASS         "12345678"             // password hotspot (>= 8 karakter)
#define WIFI_TIMEOUT_MS 15000UL                // batas tunggu konek ke WiFi (client)

// URL Web App Google Apps Script (deploy dulu -> tempel URL /exec di sini).
// Selama masih placeholder, pengiriman ke Spreadsheet dilewati.
#define SCRIPT_URL "GANTI_DENGAN_URL_WEB_APP"

// ===================== Objek global =====================
Preferences prefs;          // simpan kredensial WiFi di NVS (flash)
WebServer   server(80);     // server halaman config (mode setup)
DNSServer   dns;            // captive portal: arahkan semua domain ke ESP32
const byte  DNS_PORT = 53;

bool modeSetup = false;     // true = hotspot/portal, false = mode normal (client)

// status deteksi
int           lastPir     = LOW;   // untuk edge detection LOW->HIGH
unsigned long buzzerUntil  = 0;     // millis() batas buzzer/lampu ON
bool          outputOn     = false; // status buzzer/lampu sekarang

// ===================== Util output =====================
void setOutput(bool on) {
  digitalWrite(PIN_BUZZER, on ? HIGH : LOW);
  digitalWrite(PIN_LAMPU,  on ? HIGH : LOW);
  outputOn = on;
}

// ===================== Kirim ke Google Spreadsheet =====================
void kirimKeSheet(const String &ket) {
  if (WiFi.status() != WL_CONNECTED) return;
  if (String(SCRIPT_URL) == "GANTI_DENGAN_URL_WEB_APP") {
    Serial.println("[Sheet] SCRIPT_URL belum diisi - log dilewati.");
    return;
  }

  WiFiClientSecure client;
  client.setInsecure();  // Apps Script pakai HTTPS; lewati verifikasi sertifikat

  HTTPClient https;
  https.setFollowRedirects(HTTPC_STRICT_FOLLOW_REDIRECTS); // script.google.com -> googleusercontent.com
  String url = String(SCRIPT_URL) + "?ket=" + ket;

  if (https.begin(client, url)) {
    int code = https.GET();
    Serial.printf("[Sheet] HTTP %d\n", code);
    https.end();
  } else {
    Serial.println("[Sheet] gagal begin()");
  }
}

// ===================== Halaman web (mode setup) =====================
String htmlConfig() {
  int n = WiFi.scanNetworks();
  String opt = "";
  for (int i = 0; i < n; i++) {
    opt += "<option value=\"" + WiFi.SSID(i) + "\">" +
           WiFi.SSID(i) + " (" + String(WiFi.RSSI(i)) + " dBm)</option>";
  }
  if (n == 0) opt = "<option value=\"\">-- tidak ada WiFi terdeteksi --</option>";

  String h =
    "<!DOCTYPE html><html lang='id'><head><meta charset='UTF-8'>"
    "<meta name='viewport' content='width=device-width,initial-scale=1'>"
    "<title>Setup WiFi ESP32</title><style>"
    "body{font-family:system-ui,Arial,sans-serif;background:#0f172a;color:#e2e8f0;margin:0;padding:24px}"
    ".card{max-width:420px;margin:0 auto;background:#1e293b;border-radius:14px;padding:22px;box-shadow:0 8px 24px rgba(0,0,0,.4)}"
    "h1{font-size:20px;margin:0 0 4px}p{color:#94a3b8;font-size:14px;margin:0 0 18px}"
    "label{display:block;font-size:13px;margin:14px 0 6px;color:#cbd5e1}"
    "select,input{width:100%;box-sizing:border-box;padding:11px;border-radius:9px;border:1px solid #334155;background:#0f172a;color:#e2e8f0;font-size:15px}"
    "button{width:100%;margin-top:20px;padding:13px;border:0;border-radius:9px;background:#22c55e;color:#04210f;font-size:16px;font-weight:700}"
    ".foot{margin-top:16px;text-align:center}.foot a{color:#f87171;font-size:13px;text-decoration:none}"
    "</style></head><body><div class='card'>"
    "<h1>Setup WiFi ESP32</h1><p>Deteksi Gerak &middot; pilih WiFi rumah lalu masukkan password.</p>"
    "<form action='/save' method='POST'>"
    "<label>Nama WiFi (SSID)</label><select name='ssid'>" + opt + "</select>"
    "<label>Password WiFi</label><input type='password' name='pass' placeholder='password WiFi'>"
    "<button type='submit'>Simpan &amp; Sambungkan</button></form>"
    "<div class='foot'><a href='/reset'>Hapus WiFi tersimpan</a></div>"
    "</div></body></html>";
  return h;
}

void handleRoot()      { server.send(200, "text/html; charset=utf-8", htmlConfig()); }

void handleSave() {
  String ssid = server.arg("ssid");
  String pass = server.arg("pass");
  if (ssid.length() == 0) {
    server.send(400, "text/html; charset=utf-8",
                "<meta charset='UTF-8'><p>SSID kosong. <a href='/'>Kembali</a></p>");
    return;
  }
  prefs.begin("wifi", false);
  prefs.putString("ssid", ssid);
  prefs.putString("pass", pass);
  prefs.end();

  server.send(200, "text/html; charset=utf-8",
    "<!DOCTYPE html><meta charset='UTF-8'>"
    "<meta name='viewport' content='width=device-width,initial-scale=1'>"
    "<body style='font-family:system-ui;background:#0f172a;color:#e2e8f0;text-align:center;padding:40px'>"
    "<h2>Tersimpan &#10003;</h2><p>Menyambungkan ke <b>" + ssid + "</b>...<br>"
    "ESP32 akan restart. Hotspot ini akan hilang.</p></body>");
  Serial.printf("Kredensial disimpan: SSID=%s. Restart...\n", ssid.c_str());
  delay(1200);
  ESP.restart();
}

void handleReset() {
  prefs.begin("wifi", false);
  prefs.clear();
  prefs.end();
  server.send(200, "text/html; charset=utf-8",
    "<meta charset='UTF-8'><body style='font-family:system-ui;background:#0f172a;color:#e2e8f0;text-align:center;padding:40px'>"
    "<h2>WiFi tersimpan dihapus</h2><p>Restart...</p></body>");
  Serial.println("Kredensial WiFi dihapus. Restart...");
  delay(1000);
  ESP.restart();
}

// ===================== Mode setup (hotspot + portal) =====================
void mulaiModeSetup() {
  modeSetup = true;
  setOutput(false);
  WiFi.mode(WIFI_AP);
  WiFi.softAP(AP_SSID, AP_PASS);
  IPAddress ip = WiFi.softAPIP();
  dns.start(DNS_PORT, "*", ip);              // captive portal: semua domain -> ESP32

  server.on("/",      handleRoot);
  server.on("/save",  HTTP_POST, handleSave);
  server.on("/reset", handleReset);
  server.onNotFound(handleRoot);             // redirect captive portal ke form
  server.begin();

  Serial.println("\n=== MODE SETUP (Hotspot) ===");
  Serial.printf("Sambungkan HP ke WiFi : %s\n", AP_SSID);
  Serial.printf("Password hotspot      : %s\n", AP_PASS);
  Serial.printf("Buka browser ke        : http://%s\n", ip.toString().c_str());
}

// ===================== Coba konek sebagai client =====================
bool cobaKonekWiFi() {
  prefs.begin("wifi", true);
  String ssid = prefs.getString("ssid", "");
  String pass = prefs.getString("pass", "");
  prefs.end();

  if (ssid.length() == 0) {
    Serial.println("Belum ada kredensial WiFi tersimpan.");
    return false;
  }

  Serial.printf("Mencoba konek ke WiFi: %s\n", ssid.c_str());
  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid.c_str(), pass.c_str());

  unsigned long start = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - start < WIFI_TIMEOUT_MS) {
    delay(400);
    Serial.print(".");
  }
  Serial.println();

  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("=== MODE NORMAL (Client) ===");
    Serial.printf("Tersambung. IP: %s\n", WiFi.localIP().toString().c_str());
    return true;
  }
  Serial.println("Gagal konek WiFi (timeout).");
  return false;
}

// ===================== Setup =====================
void setup() {
  Serial.begin(115200);
  delay(300);
  pinMode(PIN_PIR, INPUT);
  pinMode(PIN_BUZZER, OUTPUT);
  pinMode(PIN_LAMPU, OUTPUT);
  setOutput(false);

  Serial.println("\nESP32 deteksi gerak - boot");

  // Coba jadi client; kalau gagal -> hotspot mode setup.
  if (!cobaKonekWiFi()) {
    mulaiModeSetup();
  }
  // Catatan: PIR HC-SR501 butuh ~30-60 dtk kalibrasi setelah power-on.
}

// ===================== Loop =====================
void loop() {
  // --- MODE SETUP: layani portal saja, deteksi nonaktif ---
  if (modeSetup) {
    dns.processNextRequest();
    server.handleClient();
    return;
  }

  // --- MODE NORMAL: deteksi gerak ---
  int pir = digitalRead(PIN_PIR);

  // Edge LOW->HIGH = gerakan baru terdeteksi
  if (pir == HIGH && lastPir == LOW) {
    Serial.println("Gerakan terdeteksi! Buzzer + Lampu ON");
    setOutput(true);
    buzzerUntil = millis() + HOLD_MS;
    kirimKeSheet("Gerakan+terdeteksi");   // log ke Spreadsheet sekali per event
  }
  lastPir = pir;

  // Hold non-blocking: matikan setelah 5 dtk lewat DAN PIR sudah LOW
  if (outputOn && millis() >= buzzerUntil && pir == LOW) {
    setOutput(false);
    Serial.println("Selesai - output OFF");
  }

  delay(50);  // ringan, tidak memblokir WiFi
}
