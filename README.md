# 💡 ESP32 IoT - Điều khiển đèn thông minh

## 🚀 Cách dùng (3 bước đơn giản)

### 1️⃣ Sửa WiFi
Mở file `IOT.ino`, sửa dòng 10-11:
```cpp
const char* WIFI_SSID = "TenWiFiCuaBan";
const char* WIFI_PASS = "MatKhauWiFi";
```

### 2️⃣ Upload lên ESP32
- Mở `IOT.ino` trong Arduino IDE
- Chọn Board: **ESP32 Dev Module**
- Chọn COM Port
- Nhấn **Upload** ⬆️

### 3️⃣ Truy cập Web
- Mở Serial Monitor (115200 baud)
- Xem địa chỉ IP (ví dụ: 192.168.1.100)
- Mở browser: `http://192.168.1.100`
- Xong! 🎉

---

## 📁 Files trong project

```
IOT/
├── IOT.ino              # File chính - Upload file này lên ESP32
├── IOT_Interface.h      # Giao diện web (tự động include)
├── IOT_Comment/         # Backup có comment
└── README.md            # File này
```

**Chỉ cần upload `IOT.ino` là đủ!**

---

## 🔧 Kết nối Hardware

```
ESP32          Sensor/Actuator
─────────────  ───────────────
GPIO 34  →     LDR (Cảm biến ánh sáng)
GPIO 25  →     PIR (Cảm biến chuyển động)
GPIO 26  →     LED / Relay
VCC      →     5V
GND      →     GND
```

---

## 🎮 Sử dụng

### Chế độ Tự động
1. Chọn "Tự động" trên web
2. Điều chỉnh ngưỡng LDR
3. Đèn sẽ bật/tắt tự động theo ánh sáng và chuyển động

### Chế độ Thủ công
1. Chọn "Thủ công" trên web
2. Nhấn "Bật" hoặc "Tắt"
3. Điều khiển đèn trực tiếp

---

## ❓ Không kết nối được WiFi?

ESP32 sẽ tự động tạo Access Point:
- **SSID**: ESP32-IoT
- **Password**: 12345678
- **IP**: http://192.168.4.1

Kết nối vào AP này để điều khiển!

---

## 🎨 Tính năng

✅ Giao diện web đẹp mắt, responsive  
✅ Điều khiển từ xa qua WiFi  
✅ Tự động hóa thông minh (LDR + PIR)  
✅ Chế độ thủ công  
✅ Cấu hình trực tiếp trên web  
✅ Real-time updates  

---

**Made with ❤️ for IoT projects**

