#include <WiFi.h>
#include <WebServer.h>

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

// ====== GIAO DIỆN WEB NHÚNG TRỰC TIẾP ======
const char PAGE_HTML[] PROGMEM = R"rawliteral(<!DOCTYPE html>
<html lang="vi">
<head>
  <meta charset="UTF-8" />
  <meta name="viewport" content="width=device-width, initial-scale=1" />
  <title>ESP32 IoT Light Dashboard</title>
  <style>
    :root{--bg:#0f172a;--card:#111827;--muted:#94a3b8;--text:#e5e7eb;--accent:#22d3ee;--ok:#10b981;--warn:#f59e0b;--danger:#ef4444}
    *{box-sizing:border-box}
    body{margin:0;background:linear-gradient(135deg,#0f172a,#1f2937);font-family:Inter,system-ui,Segoe UI,Roboto,Helvetica,Arial,sans-serif;color:var(--text)}
    .wrap{max-width:980px;margin:24px auto;padding:16px}
    .grid{display:grid;grid-template-columns:repeat(12,1fr);gap:16px}
    .card{grid-column:span 12;background:var(--card);border-radius:16px;padding:16px 18px;box-shadow:0 8px 30px rgba(0,0,0,.25)}
    @media(min-width:720px){.card.h6{grid-column:span 6}}
    h1{font-size:22px;margin:0 0 12px;letter-spacing:.3px}
    h2{font-size:16px;margin:0 0 10px;color:var(--muted)}
    .row{display:flex;gap:12px;align-items:center;flex-wrap:wrap}
    .kpi{display:flex;flex-direction:column;gap:6px}
    .kpi b{font-size:22px}
    .chip{display:inline-flex;align-items:center;gap:6px;padding:6px 10px;border-radius:999px;font-size:12px;background:#0b1220;color:var(--muted)}
    .chip.ok{color:var(--ok);background:rgba(16,185,129,.08)}
    .chip.warn{color:var(--warn);background:rgba(245,158,11,.08)}
    .chip.danger{color:var(--danger);background:rgba(239,68,68,.08)}
    button,select,input[type="number"],input[type="text"]{background:#0b1220;color:var(--text);border:1px solid #1f2a3a;padding:8px 10px;border-radius:10px}
    button{cursor:pointer}
    button.primary{border-color:transparent;background:linear-gradient(90deg,#06b6d4,#22d3ee);color:#001018}
    .row > label{min-width:160px;color:var(--muted)}
    input[type="range"]{width:280px}
    .muted{color:var(--muted)}
    .pill{padding:6px 10px;border-radius:999px;background:#0b1220}
    .footer{opacity:.7;text-align:center;margin:18px 0 6px}
    a{color:var(--accent)}
    .disabled{opacity:.5;pointer-events:none}
    .seg {display:inline-flex;border:1px solid #1f2a3a;border-radius:12px;overflow:hidden}
    .seg button{border:0;padding:8px 12px;background:transparent}
    .seg button.active{background:linear-gradient(90deg,#06b6d4,#22d3ee);color:#001018}
  </style>
</head>
<body>
  <div class="wrap">
    <h1>ESP32 IoT Light Dashboard</h1>

    <div class="grid">
      <!-- Trạng thái -->
      <section class="card h6">
        <h2>Trạng thái</h2>
        <div class="row">
          <div class="kpi"><span class="muted">LDR</span><b id="ldr">--</b></div>
          <div class="kpi"><span class="muted">Sáng/Tối</span><b id="dark">--</b></div>
          <div class="kpi"><span class="muted">PIR</span><b id="pir">--</b></div>
          <div class="kpi"><span class="muted">LED</span><b id="led">--</b></div>
        </div>
        <div class="row" style="margin-top:10px">
          <span class="chip" id="modeChip">Light Mode: --</span>
          <span class="chip" id="sysChip">System: --</span>
          <span class="chip" id="relayChip">Relay: --</span>
          <span class="chip" id="ipChip">IP: --</span>
        </div>
      </section>

      <!-- Chế độ hệ thống: Tự động / Thủ công -->
      <section class="card h6">
        <h2>Chế độ hệ thống</h2>
        <div class="row">
          <div class="seg" id="sysSeg">
            <button data-val="0" id="sysAuto">Tự động</button>
            <button data-val="1" id="sysManual">Thủ công</button>
          </div>
          <span class="muted" id="sysHint">— Auto: theo LDR/PIR · Manual: bạn điều khiển</span>
        </div>
      </section>

      <!-- Cấu hình tự động -->
      <section class="card h6">
        <h2>Cấu hình tự động</h2>
        <div class="row"><label>Ngưỡng LDR</label><input type="range" id="th" min="0" max="4095" step="1"><input type="number" id="thNum" min="0" max="4095" step="1" style="width:90px"></div>
        <div class="row"><label>Hysteresis</label><input type="range" id="hyst" min="0" max="300" step="1"><input type="number" id="hystNum" min="0" max="300" step="1" style="width:90px"></div>
        <div class="row"><label>Giữ sáng (ms)</label><input type="number" id="hold" min="0" max="10000" step="100" style="width:120px"></div>
        <div class="row">
          <label>Light Mode</label>
          <select id="mode">
            <option value="0">Sáng liên tục / Tối theo PIR</option>
            <option value="1">Tối liên tục / Sáng theo PIR</option>
          </select>
        </div>
        <div class="row"><label>Relay active LOW</label>
          <select id="inv"><option value="0">No</option><option value="1">Yes</option></select>
        </div>
        <div class="row" style="margin-top:10px">
          <button class="primary" id="save">Lưu cấu hình</button>
          <button id="refresh">Làm mới</button>
        </div>
      </section>

      <!-- Điều khiển thủ công -->
      <section class="card h6">
        <h2>Điều khiển thủ công</h2>
        <div class="row" id="manualRow">
          <button id="on">Bật</button>
          <button id="off">Tắt</button>
          <span class="muted">(Chỉ hoạt động khi hệ thống = Thủ công)</span>
        </div>
      </section>

      <!-- Log -->
      <section class="card h6">
        <h2>Nhật ký</h2>
        <pre id="log" style="height:160px;overflow:auto;background:#0b1220;border:1px solid #1f2a3a;border-radius:10px;padding:10px"></pre>
      </section>
    </div>

    <div class="footer muted">API: <code>/api/state</code>, <code>/api/config</code>, <code>/api/manual</code></div>
  </div>

  <script>
    const $ = (s)=>document.querySelector(s);
    const log = (m)=>{const el=$('#log');const t=new Date().toLocaleTimeString();el.textContent += `[${t}] ${m}\n`;el.scrollTop=el.scrollHeight;}

    const ui = {
      ldr: $('#ldr'), dark: $('#dark'), pir: $('#pir'), led: $('#led'),
      th: $('#th'), thNum: $('#thNum'),
      hyst: $('#hyst'), hystNum: $('#hystNum'),
      hold: $('#hold'), mode: $('#mode'), inv: $('#inv'),
      modeChip: $('#modeChip'), sysChip: $('#sysChip'), relayChip: $('#relayChip'), ipChip: $('#ipChip'),
      manualRow: $('#manualRow'),
      sysAuto: $('#sysAuto'), sysManual: $('#sysManual'), sysSeg: $('#sysSeg')
    };

    // Range <-> Number bind
    [['th','thNum'],['hyst','hystNum']].forEach(([a,b])=>{
      ui[a].addEventListener('input',()=>ui[b].value=ui[a].value);
      ui[b].addEventListener('input',()=>ui[a].value=ui[b].value);
    });

    function setSeg(val){
      [...ui.sysSeg.querySelectorAll('button')].forEach(btn=>{
        btn.classList.toggle('active', btn.dataset.val === String(val));
      });
    }
    function updateManualUI(system){
      const manual = Number(system) === 1;
      ui.manualRow.classList.toggle('disabled', !manual);
      ui.sysChip.textContent = 'System: ' + (manual ? 'Thủ công' : 'Tự động');
      setSeg(system);
    }

    async function fetchState(){
      try{
        const r = await fetch('/api/state');
        const j = await r.json();
        ui.ldr.textContent = j.ldr;
        ui.dark.innerHTML = j.isDark? '<span class="chip warn">Tối</span>' : '<span class="chip ok">Sáng</span>';
        ui.pir.innerHTML = j.pir? '<span class="chip ok">Có chuyển động</span>' : '<span class="chip">Không</span>';
        ui.led.innerHTML = j.led? '<span class="chip ok">BẬT</span>' : '<span class="chip">TẮT</span>';
        ui.th.value = ui.thNum.value = j.threshold;
        ui.hyst.value = ui.hystNum.value = j.hyst;
        ui.hold.value = j.hold_ms;
        ui.mode.value = j.mode;
        ui.inv.value = j.invert;
        ui.modeChip.textContent = 'Light Mode: ' + (j.mode==0? 'Sáng liên tục / Tối theo PIR' : 'Tối liên tục / Sáng theo PIR');
        ui.relayChip.textContent = 'Relay: ' + (j.invert? 'Active LOW' : 'Active HIGH');
        if(j.ip) ui.ipChip.textContent = 'IP: ' + j.ip;
        updateManualUI(j.system);
      }catch(e){log('Lỗi lấy trạng thái: '+e)}
    }

    async function save(){
      const p = new URLSearchParams({
        threshold: ui.th.value,
        hyst: ui.hyst.value,
        hold: ui.hold.value,
        mode: ui.mode.value,
        invert: ui.inv.value,
        // system đổi riêng qua nút seg
      });
      try{
        const r = await fetch('/api/config', {method:'POST', headers:{'Content-Type':'application/x-www-form-urlencoded'}, body:p});
        if(r.ok){log('Đã lưu cấu hình tự động'); fetchState();}
        else{log('Lưu cấu hình thất bại')}
      }catch(e){log('Lỗi lưu cấu hình: '+e)}
    }

    async function setSystem(val){
      const p = new URLSearchParams({ system: String(val) });
      try{
        const r = await fetch('/api/config', {method:'POST', headers:{'Content-Type':'application/x-www-form-urlencoded'}, body:p});
        if(r.ok){log('Chuyển chế độ hệ thống: ' + (val==1?'Thủ công':'Tự động')); updateManualUI(val); fetchState();}
        else{log('Đổi chế độ hệ thống thất bại')}
      }catch(e){log('Lỗi setSystem: '+e)}
    }

    async function manual(on){
      try{
        const r = await fetch('/api/manual?led='+ (on?1:0), {method:'POST'});
        if(r.ok){log('Thủ công: '+(on?'BẬT':'TẮT')); fetchState();}
        else{log('Không thực hiện được (chưa chuyển sang Thủ công)')}
      }catch(e){log('Lỗi manual: '+e)}
    }

    ui.sysAuto.onclick = ()=>setSystem(0);
    ui.sysManual.onclick = ()=>setSystem(1);
    $('#save').onclick = save;
    $('#refresh').onclick = fetchState;
    $('#on').onclick = ()=>manual(true);
    $('#off').onclick = ()=>manual(false);

    setInterval(fetchState, 1000);
    fetchState();
  </script>
</body>
</html>)rawliteral";

// (fallback)
const char PAGE_FALLBACK[] PROGMEM = R"HTML(
<!DOCTYPE html><html lang="vi"><meta charset="utf-8"><meta name="viewport" content="width=device-width">
<body style="font-family:system-ui;padding:16px">
  <h2>Thiếu index.html</h2>
  <p>Đang dùng trang fallback vì chưa có PAGE_HTML.</p>
  <p>API: <code>/api/state</code>, <code>/api/config</code>, <code>/api/manual</code></p>
</body></html>
)HTML";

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
