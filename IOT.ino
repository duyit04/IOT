#include <WiFi.h>
#include <WebServer.h>
#include "IOT_Interface.h"  // File giao diện web

// ====== CHÂN NỐI PHẦN CỨNG ======
#define PIN_LDR 34     // ADC1 (input only)
#define PIN_PIR 25     // PIR OUT
#define PIN_LED 26     // LED / Relay IN

// ====== WIFI ======
const char* WIFI_SSID = "KyKuBe";
const char* WIFI_PASS = "000000000";
// AP fallback
const char* AP_SSID = "ESP32-IoT";
const char* AP_PASS = "12345678";

// ====== CHẾ ĐỘ HỆ THỐNG ======
enum SystemMode { SYSTEM_AUTO = 0, SYSTEM_MANUAL = 1 };
volatile int SYSTEM_MODE = SYSTEM_AUTO;   // <--- Chế độ hệ thống (Auto/Manual)

// ====== LOGIC ÁNH SÁNG ======
enum LightMode {
  MODE_BRIGHT_ALWAYS_ON = 0, // Sáng liên tục / Tối theo PIR
  MODE_DARK_ALWAYS_ON   = 1  // Tối liên tục / Sáng theo PIR
};
volatile int  MODE_SELECT   = MODE_BRIGHT_ALWAYS_ON;

volatile int  LDR_THRESHOLD = 1800;     // 0..4095 (chỉnh trên web)
volatile int  LDR_HYST      = 80;       // chống nhấp nháy
volatile unsigned long HOLD_MS = 1000;  // giữ sáng khi theo PIR
volatile bool INVERT_RELAY  = false;    // true nếu relay active LOW

bool isDark = false;
unsigned long lightOnUntil = 0;
bool ledState = false;

// ====== MANUAL STATE (khi SYSTEM_MANUAL) ======
bool manualState = false; // giá trị đèn khi ở chế độ THỦ CÔNG

// ====== WEB SERVER ======
WebServer server(80);

// ====== TIỆN ÍCH ======
String ipStr() {
  if (WiFi.status() == WL_CONNECTED) return WiFi.localIP().toString();
  return WiFi.softAPIP().toString();
}

void writeLED(bool on) {
  bool level = INVERT_RELAY ? !on : on;
  digitalWrite(PIN_LED, level ? HIGH : LOW);
  ledState = on;
}

// ====== HTTP HANDLERS ======
void handleRoot() {
  server.send_P(200, "text/html; charset=utf-8", PAGE_HTML);
}

void handleState() {
  int ldr = analogRead(PIN_LDR);
  int pir = digitalRead(PIN_PIR);

  // Hysteresis cho sáng/tối
  if (!isDark && ldr < (LDR_THRESHOLD - LDR_HYST)) isDark = true;
  else if (isDark && ldr > (LDR_THRESHOLD + LDR_HYST)) isDark = false;

  String json = "{";
  json += "\"ldr\":" + String(ldr) + ",";
  json += "\"pir\":" + String(pir) + ",";
  json += "\"isDark\":" + String(isDark ? 1 : 0) + ",";
  json += "\"led\":" + String(ledState ? 1 : 0) + ",";
  json += "\"threshold\":" + String(LDR_THRESHOLD) + ",";
  json += "\"hyst\":" + String(LDR_HYST) + ",";
  json += "\"hold_ms\":" + String(HOLD_MS) + ",";
  json += "\"mode\":" + String(MODE_SELECT) + ",";
  json += "\"invert\":" + String(INVERT_RELAY ? 1 : 0) + ",";
  json += "\"system\":" + String(SYSTEM_MODE) + ",";
  json += "\"ip\":\"" + ipStr() + "\"";
  json += "}";
  server.send(200, "application/json", json);
}

void handleConfig() {
  // POST x-www-form-urlencoded: threshold, hyst, hold, mode, invert, system
  if (server.hasArg("threshold")) LDR_THRESHOLD = constrain(server.arg("threshold").toInt(), 0, 4095);
  if (server.hasArg("hyst"))      LDR_HYST      = constrain(server.arg("hyst").toInt(), 0, 300);
  if (server.hasArg("hold"))      HOLD_MS       = constrain(server.arg("hold").toInt(), 0, 30000);
  if (server.hasArg("mode"))      MODE_SELECT   = constrain(server.arg("mode").toInt(), 0, 1);
  if (server.hasArg("invert"))    INVERT_RELAY  = (server.arg("invert").toInt() == 1);
  if (server.hasArg("system"))    SYSTEM_MODE   = constrain(server.arg("system").toInt(), 0, 1);

  server.send(200, "text/plain", "OK");
}

void handleManual() {
  // Chỉ cho phép khi đang ở chế độ THỦ CÔNG
  if (SYSTEM_MODE != SYSTEM_MANUAL) {
    server.send(409, "text/plain", "System mode is AUTO. Switch to MANUAL first.");
    return;
  }
  if (!server.hasArg("led")) {
    server.send(400, "text/plain", "led param required");
    return;
  }
  bool on = (server.arg("led").toInt() == 1);
  manualState = on;
  writeLED(on);
  server.send(200, "text/plain", "OK");
}

// ====== SETUP & LOOP ======
void setup() {
  Serial.begin(115200);

  pinMode(PIN_PIR, INPUT_PULLDOWN);
  pinMode(PIN_LED, OUTPUT);

  analogReadResolution(12);
  analogSetPinAttenuation(PIN_LDR, ADC_11db);

  // Kết nối Wi-Fi hoặc tạo AP
  if (strlen(WIFI_SSID) > 0) {
    WiFi.mode(WIFI_STA);
    WiFi.begin(WIFI_SSID, WIFI_PASS);
    Serial.printf("Connecting to WiFi %s", WIFI_SSID);
    unsigned long t0 = millis();
    while (WiFi.status() != WL_CONNECTED && millis() - t0 < 8000) {
      delay(300); Serial.print(".");
    }
    Serial.println();
  }
  if (WiFi.status() != WL_CONNECTED) {
    WiFi.mode(WIFI_AP);
    WiFi.softAP(AP_SSID, AP_PASS);
    Serial.printf("AP started: %s  pass:%s  IP:%s\n", AP_SSID, AP_PASS, WiFi.softAPIP().toString().c_str());
  } else {
    Serial.printf("WiFi connected: %s  IP:%s\n", WIFI_SSID, WiFi.localIP().toString().c_str());
  }

  // ROUTES
  server.on("/", HTTP_GET, handleRoot);
  server.on("/api/state", HTTP_GET, handleState);
  server.on("/api/config", HTTP_POST, handleConfig);
  server.on("/api/manual", HTTP_POST, handleManual);
  server.begin();
  Serial.println("HTTP server started");

  // Chờ PIR ổn định để tránh bật sai ngay lúc khởi động
  Serial.println("Ổn định PIR 10s...");
  delay(10000);
}

void loop() {
  server.handleClient();

  int ldr = analogRead(PIN_LDR);
  int pir = digitalRead(PIN_PIR);

  // Cập nhật isDark với hysteresis
  if (!isDark && ldr < (LDR_THRESHOLD - LDR_HYST)) isDark = true;
  else if (isDark && ldr > (LDR_THRESHOLD + LDR_HYST)) isDark = false;

  bool nextLed = ledState;

  if (SYSTEM_MODE == SYSTEM_MANUAL) {
    // BỎ QUA LOGIC AUTO, giữ theo manualState
    nextLed = manualState;
  } else {
    // ====== LOGIC TỰ ĐỘNG ======
    if (MODE_SELECT == MODE_BRIGHT_ALWAYS_ON) {
      // Sáng liên tục / Tối theo PIR
      if (!isDark) {
        nextLed = true;
      } else {
        if (pir == HIGH) {
          lightOnUntil = millis() + HOLD_MS;
          nextLed = true;
        } else if (millis() > lightOnUntil) {
          nextLed = false;
        }
      }
    } else { // MODE_DARK_ALWAYS_ON
      // Tối liên tục / Sáng theo PIR
      if (isDark) {
        nextLed = true;
      } else {
        if (pir == HIGH) {
          lightOnUntil = millis() + HOLD_MS;
          nextLed = true;
        } else if (millis() > lightOnUntil) {
          nextLed = false;
        }
      }
    }
  }

  if (nextLed != ledState) writeLED(nextLed);

  static unsigned long lastLog = 0;
  if (millis() - lastLog > 1000) {
    lastLog = millis();
    Serial.printf("IP=%s  LDR=%d  isDark=%d  PIR=%d  LED=%d  TH=%d ±%d  hold=%lu  lightMode=%d inv=%d  system=%d manual=%d\n",
                  ipStr().c_str(), ldr, (int)isDark, pir, (int)ledState,
                  LDR_THRESHOLD, LDR_HYST, HOLD_MS, MODE_SELECT, INVERT_RELAY,
                  SYSTEM_MODE, manualState?1:0);
  }

  delay(10);
}
