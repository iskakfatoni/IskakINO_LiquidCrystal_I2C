# 🚀 Release Notes: IskakINO_LiquidCrystal_I2C v1.2.0

**IskakINO_LiquidCrystal_I2C v1.2.0** menghadirkan rilis **Pre-Compiled Full** untuk kompilasi lebih cepat dan distribusi modular lintas **Arduino AVR**, **ESP8266**, dan **ESP32**, sekaligus peningkatan kompatibilitas API, efisiensi I2C, dan penghematan SRAM AVR.

---

## ✨ Fitur Baru & Peningkatan Utama

### 1. 📦 Paket Pre-Compiled Multi-Arsitektur (`.a`)
* Kompilasi lebih cepat tanpa membangun ulang source internal `.cpp`.
* Mencakup target MCU:
  * **AVR:** `atmega328p` (Uno/Nano), `atmega2560` (Mega), `atmega32u4` (Leonardo/Pro Micro)
  * **ESP8266:** `esp8266` (NodeMCU/Wemos D1)
  * **ESP32:** `esp32`, `esp32s2`, `esp32s3`, `esp32c3`, `esp32c6`

### 2. 🔌 Kompatibilitas & Kontrol Runtime
* **Konstruktor 3-Parameter:** `LiquidCrystal_I2C(addr, cols, rows)` kini didukung penuh.
* **Return Status `bool begin()`:** Mengembalikan `true` jika LCD terdeteksi dan siap digunakan, `false` jika gagal.
* **Multi-Bus I2C:** `setWire(&Wire1)` untuk penggunaan bus I2C sekunder.
* **Kontrol Runtime:** `enableSplashScreen(bool)` dan `setDebug(bool)` menggantikan kebutuhan macro compile-time.

### 3. 💾 Optimasi I2C & SRAM AVR
* **I2C ~33% Lebih Cepat:** Menghilangkan transmisi `_expanderWrite()` redundan pada `_write4bits()`.
* **Ikon `PROGMEM` + `createChar_P()`:** Preset ikon di `IskakINO_LCD_Icons.h` disimpan di Flash AVR, menghemat SRAM pada Uno/Nano.
* **Buffer `printFormatted()`:** Default diperbesar menjadi `64` byte.

---

## 🐛 Perbaikan Bug
* Memperbaiki deadlock demo pada `examples/12_NewFeatures_v110` dan I2C bus flooding pada `examples/08_MenuNavigation`.
* Memperbaiki error kompilasi overload `write(0)` pada compiler modern di `examples/04_CustomCharacter` dan `examples/10_LogoAnimation`.
* Memperbaiki guard `isConnected()` saat `_addr == 0x00`, clipping baris pada `printCenter()`, serta padding teks pendek pada `scrollTextStart()`.

---

### 📦 Cara Pemasangan / Update
1. Melalui **Arduino Library Manager**: Cari `IskakINO_LiquidCrystal_I2C` lalu klik **Update**.
2. Manual via ZIP: Unduh rilis dari [GitHub Repository](https://github.com/iskakfatoni/IskakINO_LiquidCrystal_I2C/releases/tag/1.2.0) lalu pasang melalui menu **Sketch -> Include Library -> Add .ZIP Library**.
