#pragma once
#include <Arduino.h>
#include <Wire.h>
#include <Print.h>
#include <stdarg.h>

#if defined(__AVR__)
#include <avr/pgmspace.h>
#else
#include <pgmspace.h>
#endif

/* =========================================================
   Compile-time configuration
========================================================= */
#ifndef LCD_ENABLE_SERIAL_DEBUG
#define LCD_ENABLE_SERIAL_DEBUG 0
#endif

// Ukuran buffer internal untuk printFormatted().
#ifndef LCD_PRINTF_BUFFER_SIZE
#define LCD_PRINTF_BUFFER_SIZE 64
#endif

/* =========================================================
   PCF8574 Pin Mapping
========================================================= */
#define LCD_EN 0b00000100
#define LCD_RW 0b00000010
#define LCD_RS 0b00000001
#define LCD_BACKLIGHT 0x08
#define LCD_NOBACKLIGHT 0x00

// Aliases for backward compatibility
#ifndef En
#define En LCD_EN
#endif
#ifndef Rw
#define Rw LCD_RW
#endif
#ifndef Rs
#define Rs LCD_RS
#endif

/* =========================================================
   HD44780 Commands
========================================================= */
#define LCD_CLEARDISPLAY 0x01
#define LCD_RETURNHOME 0x02
#define LCD_ENTRYMODESET 0x04
#define LCD_DISPLAYCONTROL 0x08
#define LCD_CURSORSHIFT 0x10
#define LCD_FUNCTIONSET 0x20
#define LCD_SETCGRAMADDR 0x40
#define LCD_SETDDRAMADDR 0x80

/* =========================================================
   Entry Mode Flags
========================================================= */
#define LCD_ENTRYRIGHT 0x00
#define LCD_ENTRYLEFT 0x02
#define LCD_ENTRYSHIFTINCREMENT 0x01
#define LCD_ENTRYSHIFTDECREMENT 0x00

/* =========================================================
   Display Control Flags
========================================================= */
#define LCD_DISPLAYON 0x04
#define LCD_DISPLAYOFF 0x00
#define LCD_CURSORON 0x02
#define LCD_CURSOROFF 0x00
#define LCD_BLINKON 0x01
#define LCD_BLINKOFF 0x00

/* =========================================================
   Function Set Flags
========================================================= */
#define LCD_8BITMODE 0x10
#define LCD_4BITMODE 0x00
#define LCD_2LINE 0x08
#define LCD_1LINE 0x00
#define LCD_5x10DOTS 0x04
#define LCD_5x8DOTS 0x00

/* =========================================================
   Cursor / Display Shift Flags
========================================================= */
#define LCD_DISPLAYMOVE 0x08
#define LCD_CURSORMOVE 0x00
#define LCD_MOVERIGHT 0x04
#define LCD_MOVELEFT 0x00

/* =========================================================
   Reserved custom-character slots
   (0-7 tersedia di HD44780; slot 7 dipakai internal utk progress bar)
========================================================= */
#define LCD_PROGRESSBAR_CHAR_LOC 7

/* =========================================================
   Class Definition
========================================================= */
class LiquidCrystal_I2C : public Print {
public:
    LiquidCrystal_I2C(uint8_t cols, uint8_t rows);
    LiquidCrystal_I2C(uint8_t addr, uint8_t cols, uint8_t rows);

    /* Basic control */
    bool begin();
    void clear();
    void home();
    void setCursor(uint8_t col, uint8_t row);

    /* Display control */
    void display();
    void noDisplay();
    void cursor();
    void noCursor();
    void blink();
    void noBlink();

    /* Backlight */
    void backlight();
    void noBacklight();

    // Auto-off backlight setelah idle sekian ms.
    // 0 = nonaktif (default). Aktivitas dihitung dari setiap write()/print().
    // WAJIB panggil update() di loop() supaya timer ini berjalan.
    void setBacklightTimeout(unsigned long timeoutMs);

    /* Scrolling (bawaan HD44780 - geser seluruh display) */
    void scrollDisplayLeft();
    void scrollDisplayRight();
    void leftToRight();
    void rightToLeft();
    void autoscroll();
    void noAutoscroll();

    /* Address control */
    // Bisa dipanggil kapan saja. Jika dipanggil setelah begin(),
    // LCD otomatis di-reinit dengan alamat baru.
    void setAddress(uint8_t addr);
    uint8_t getAddress() const;

    /* Custom character */
    void createChar(uint8_t location, const uint8_t charmap[]);
    void createChar_P(uint8_t location, const uint8_t charmap[]);

    /* Custom I2C bus selection (e.g., Wire1 on ESP32/STM32/Mega) */
    void setWire(TwoWire* wire);

    /* Splash screen runtime control */
    void enableSplashScreen(bool enable = true);

    /* Serial debug runtime control */
    void setDebug(bool enable = true);

    /* Print override */
    virtual size_t write(uint8_t);

    /* ===================== Text Helpers ===================== */
    void printCenter(const char* text, int row);
    void printCenter(const String& text, int row);

    // Versi BLOCKING (dipertahankan untuk backward compatibility)
    void typewriter(const char* text, int row, int delayTime = 100);
    void typewriter(const String& text, int row, int delayTime = 100);

    /* ================ Non-blocking typewriter ================
       Pola pemakaian:
         lcd.typewriterStart("Hello World", 0);
         // di loop():
         lcd.update();
    ================================================================= */
    void typewriterStart(const char* text, int row, int delayTime = 100);
    void typewriterStart(const String& text, int row, int delayTime = 100);
    void typewriterStop();
    bool isTypewriterActive() const;

    /* ================ Auto horizontal scroll text ================
       Untuk teks yang lebih panjang dari lebar layar.
       Non-blocking, jalan lewat update().
    ================================================================= */
    void scrollTextStart(const char* text, int row, uint16_t intervalMs = 300);
    void scrollTextStart(const String& text, int row, uint16_t intervalMs = 300);
    void scrollTextStop();
    bool isScrollActive() const;

    // Panggil sekali tiap loop() — menjalankan timer non-blocking untuk
    // typewriterStart(), scrollTextStart(), dan setBacklightTimeout().
    void update();

    /* Progress bar built-in (0-100%) */
    void drawProgressBar(uint8_t percent, uint8_t row);

    /* printf-style formatted print
       Contoh: lcd.printFormatted("Suhu: %d C", suhu);
       Catatan: AVR libc tidak mendukung %f tanpa konfigurasi linker khusus. */
    void printFormatted(const char* format, ...);

    bool isConnected(); // Fitur cek koneksi hardware

private:
    void _command(uint8_t value);
    void _send(uint8_t value, uint8_t mode);
    void _write4bits(uint8_t value);
    void _pulseEnable(uint8_t data);
    void _expanderWrite(uint8_t data);
    void _scanAddress();
    void _printCenterImpl(const char* text, int row);
    void _typewriterBlockingImpl(const char* text, int row, int delayTime);
    void _showSplashScreen();

    uint8_t _cols;
    uint8_t _rows;
    uint8_t _addr;
    bool _backlight;
    bool _initialized;
    uint8_t _displayfunction;
    uint8_t _displaycontrol;
    uint8_t _displaymode;
    TwoWire* _wire;
    bool _showSplash;
    bool _debug;

    static bool _wireInitialized;

public:
    static void useExternalWireBegin();
private:

    // --- State non-blocking ---
    String _twBuffer;          // penyimpan teks aktif untuk typewriter/scroll
    uint8_t _twIndex;
    uint8_t _twRow;
    uint16_t _twIntervalMs;
    unsigned long _twLastMillis;
    bool _twActive;
    bool _twIsScrollMode;      // true = mode scrollText, false = mode typewriter

    unsigned long _backlightTimeoutMs;   // 0 = nonaktif
    unsigned long _lastActivityMillis;

    bool _progressBarReady;
};
