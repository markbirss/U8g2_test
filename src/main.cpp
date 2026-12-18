#include <Arduino.h>
#include <U8g2lib.h>
#include <Adafruit_GFX.h>
#include <FT6336U.h>

#ifdef U8X8_HAVE_HW_SPI
#include <SPI.h>
#endif
#ifdef U8X8_HAVE_HW_I2C
#include <Wire.h>
#endif

// 1. DISPLAY PIN DEFINITIONS (SPI0: SCK=GP2, MOSI=GP3)
#define DISP_CS     5
#define DISP_DC     6
#define DISP_TE     7    // Not yet used for U8G2
#define DISP_RESET 10

// 2. TOUCH PIN DEFINITIONS (I2C0)
#define TOUCH_SDA   8
#define TOUCH_SCL   9
#define TOUCH_RST  11
#define TOUCH_INT  12

// 3. U8G2 CONSTRUCTOR for ST7305 300x400
U8G2_ST7305_300X400_F_4W_HW_SPI u8g2(U8G2_R0, DISP_CS, DISP_DC, DISP_RESET);

// 4. FT6336U TOUCH INSTANCE
FT6336U ft6336u(TOUCH_RST, TOUCH_INT);
FT6336U_TouchPointType tp;

// 5. THE BRIDGE CLASS
class U8g2_GFX_Bridge : public Adafruit_GFX {
public:
  U8g2_GFX_Bridge(U8G2 &u8g2_ref)
    : Adafruit_GFX(u8g2_ref.getDisplayWidth(), u8g2_ref.getDisplayHeight()), _u8g2(u8g2_ref) {}

  void drawPixel(int16_t x, int16_t y, uint16_t color) override {
    _u8g2.setDrawColor(color);
    _u8g2.drawPixel(x, y);
  }

private:
  U8G2 &_u8g2;
};

U8g2_GFX_Bridge display(u8g2);

// Track last touch point to draw on screen
int16_t lastTouchX = -1;
int16_t lastTouchY = -1;

// Helper function to center text horizontally at a given Y position
void printCentered(const char* text, int16_t y, uint8_t textSize) {
  int16_t x1, y1;
  uint16_t w, h;
  display.setTextSize(textSize);
  display.getTextBounds(text, 0, y, &x1, &y1, &w, &h);
  int16_t x = (display.width() - w) / 2;
  display.setCursor(x, y);
  display.print(text);
}

void drawUI() {
  u8g2.clearBuffer();
  display.setTextColor(1);

  // --- Header & 2px Divider Line ---
  display.setCursor(10, 12);
  display.setTextSize(2);
  display.print("Adafruit U8G2 GFX Test");
  display.fillRect(4, 32, 292, 2, 1);

  // --- Centered Static UI Elements ---
  printCentered("YDP420HT004-V3 DISPLAY", 44, 2);
  printCentered("ST7305 300X400 B/W", 66, 2);
  printCentered("WITH FT3269 TOUCH", 88, 2);

  // --- 2px Thick Border Inset by 4px ---
  display.drawRect(4, 4, 292, 392, 1);
  display.drawRect(5, 5, 290, 390, 1);

  // --- Centered Live Touch Coordinates ---
  if (lastTouchX >= 0 && lastTouchY >= 0) {
    char touchBuf[32];
    snprintf(touchBuf, sizeof(touchBuf), "Touch: %d, %d", lastTouchX, lastTouchY);
    printCentered(touchBuf, 150, 2);

    // Draw a crosshair marker at the touched spot
    display.drawCircle(lastTouchX, lastTouchY, 12, 1);
    display.drawLine(lastTouchX - 16, lastTouchY, lastTouchX + 16, lastTouchY, 1);
    display.drawLine(lastTouchX, lastTouchY - 16, lastTouchX, lastTouchY + 16, 1);
  } else {
    printCentered("Touch screen...", 150, 2);
  }

  u8g2.sendBuffer();
}

void setup() {
  Serial.begin(115200);

  // Initialize RP2040 I2C pins before starting FT6336U
  Wire.setSDA(TOUCH_SDA);
  Wire.setSCL(TOUCH_SCL);
  ft6336u.begin();

  // Initialize ST7305 display
  u8g2.begin();

  // Initial screen render
  drawUI();
}

void loop() {
  // Poll touch controller
  tp = ft6336u.scan();

  if (tp.touch_count > 0) {
    lastTouchX = tp.tp[0].x;
    lastTouchY = tp.tp[0].y;
    Serial.printf("Touches: %d | P1: (%d, %d)\n", tp.touch_count, lastTouchX, lastTouchY);

    // Redraw display only when touched to avoid unnecessary SPI traffic
    drawUI();
  }

  delay(20); // ~50Hz touch polling rate
}
