# 📂 Interface Files - Giao diện Web tách riêng

## 📋 Mục đích

Thư mục này chứa **3 file giao diện tách riêng** để dễ đọc, dễ trình bày và dễ bảo trì:

```
interface/
├── index.html   → Cấu trúc HTML (287 dòng)
├── style.css    → Styling CSS (644 dòng)
├── script.js    → Logic JavaScript (455 dòng)
└── README.md    → File này
```

---

## 🎯 Vai trò từng file

### 1️⃣ `index.html` - Cấu trúc trang web

**Chức năng:**
- Định nghĩa cấu trúc HTML của dashboard
- Chứa các sections: Header, Status, Config, Controls, Log
- Link đến file CSS và JavaScript

**Nội dung chính:**
```html
- Header với logo và title
- Status Grid: LDR, PIR, LED indicators
- System Mode: Auto/Manual toggle
- Configuration Form: Threshold, Hysteresis, Hold time
- Manual Controls: ON/OFF buttons
- Activity Log: Real-time log display
- Footer: API info và connection status
```

---

### 2️⃣ `style.css` - Giao diện và màu sắc

**Chức năng:**
- CSS Variables cho theme colors
- Layout với CSS Grid và Flexbox
- Animations (fadeIn, pulse, hover effects)
- Responsive design (mobile, tablet, desktop)
- Component styling (cards, buttons, chips, forms)

**Highlights:**
```css
- Dark theme với gradients
- 17 CSS Variables (colors, spacing, transitions)
- Custom range sliders
- Hover effects với transforms
- Progress bars cho LDR
- Status chips với color coding
- Custom scrollbar cho log
- Responsive breakpoints @768px
```

---

### 3️⃣ `script.js` - Logic và xử lý

**Chức năng:**
- Gọi API ESP32 (/api/state, /api/config, /api/manual)
- Update UI real-time (mỗi 1 giây)
- Xử lý user interactions (buttons, inputs)
- State management
- Keyboard shortcuts (Ctrl+S, Ctrl+R)

**Functions chính:**
```javascript
fetchState()      → Lấy trạng thái từ ESP32
saveConfig()      → Lưu cấu hình
setSystemMode()   → Đổi Auto/Manual
manualControl()   → Bật/Tắt đèn
log()             → Ghi log với timestamp
syncInputs()      → Sync range ↔ number
```

---

## 🔧 Cách sử dụng

### A. Trình bày / Demo (Không cần ESP32)

**Mở trực tiếp trong browser:**
```bash
1. Click phải vào index.html
2. Chọn "Open with" → Chrome/Firefox
3. Giao diện sẽ hiện ra (nhưng không kết nối ESP32)
```

**Dùng Live Server (VS Code):**
```bash
1. Cài extension: Live Server
2. Right-click index.html → Open with Live Server
3. Browser tự động mở với hot-reload
```

---

### B. Chạy thật với ESP32 (Cần SPIFFS)

**Bước 1: Upload files lên ESP32 SPIFFS**
```bash
1. Copy 3 files vào: data/web/
2. Tools → ESP32 Sketch Data Upload
3. Đợi upload hoàn tất
```

**Bước 2: Cập nhật code ESP32**
```cpp
#include <SPIFFS.h>

void setup() {
  // Khởi động SPIFFS
  if (!SPIFFS.begin(true)) {
    Serial.println("SPIFFS Mount Failed");
    return;
  }
  
  // Serve files
  server.on("/", HTTP_GET, []() {
    File file = SPIFFS.open("/web/index.html", "r");
    server.streamFile(file, "text/html");
    file.close();
  });
  
  server.on("/style.css", HTTP_GET, []() {
    File file = SPIFFS.open("/web/style.css", "r");
    server.streamFile(file, "text/css");
    file.close();
  });
  
  server.on("/script.js", HTTP_GET, []() {
    File file = SPIFFS.open("/web/script.js", "r");
    server.streamFile(file, "application/javascript");
    file.close();
  });
  
  // ... existing API routes ...
}
```

**Bước 3: Upload code và test**
```bash
1. Upload IOT.ino lên ESP32
2. Truy cập http://[IP-ESP32]
3. Giao diện load từ SPIFFS!
```

---

## ✨ Ưu điểm

### So với code gộp trong IOT_Interface.h:

| Tiêu chí | Gộp (.h) | Tách riêng (interface/) |
|----------|----------|-------------------------|
| **Dễ đọc** | ❌ Khó | ✅ Rất dễ |
| **Dễ sửa** | ❌ Khó | ✅ Rất dễ |
| **Trình bày** | ❌ Không thể | ✅ Hoàn hảo |
| **Debug** | ❌ Khó | ✅ Dễ (DevTools) |
| **Học tập** | ❌ Rối | ✅ Rõ ràng |
| **Tái sử dụng** | ❌ Không | ✅ Có thể |
| **Kích thước** | Nhỏ | Lớn hơn |
| **Setup** | Đơn giản | Phức tạp hơn |

---

## 📊 Thống kê

```
HTML:  287 dòng  (~12KB)
CSS:   644 dòng  (~18KB)
JS:    455 dòng  (~15KB)
───────────────────────────
Tổng:  1386 dòng (~45KB)
```

**So với:**
- IOT_Interface.h gộp: 1188 dòng (~40KB)
- IOT_Interface.h minified: 106 dòng (~15KB)

---

## 🎨 Customization

### Đổi màu theme:
```css
/* style.css - dòng 11-23 */
:root {
  --accent: #22d3ee;        /* Màu chính */
  --success: #10b981;       /* Xanh lá */
  --warning: #f59e0b;       /* Cam */
  --danger: #ef4444;        /* Đỏ */
}
```

### Thay đổi polling rate:
```javascript
/* script.js - dòng 397 */
setInterval(fetchState, 1000);  // 1000ms = 1s
```

### Thêm tính năng mới:
```javascript
/* script.js - cuối file */
const myCustomFeature = () => {
  // Your code here
};
```

---

## 🐛 Debug

**Mở Console (F12) và gõ:**
```javascript
// Xem state
window.iotApp.state

// Gọi API thủ công
window.iotApp.fetchState()
window.iotApp.saveConfig()
window.iotApp.manualControl(true)

// Log custom
window.iotApp.log('Test message', 'info')
```

---

## 📖 Tài liệu tham khảo

- **HTML**: Semantic HTML5, Accessibility
- **CSS**: Grid, Flexbox, CSS Variables, Animations
- **JavaScript**: ES6+, Async/Await, Fetch API
- **ESP32**: WebServer, SPIFFS

---

**Lưu ý:** Files này **chỉ để trình bày và học tập**. ESP32 vẫn dùng code trong `IOT_Interface.h` (inline mode) để chạy.

Muốn ESP32 dùng files này → Cần setup SPIFFS (xem phần B).

