#include "Display.h"

#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Wire.h>

#include "app_config.h"

namespace display {
namespace {

constexpr uint8_t LINES = 5;
constexpr uint8_t COLUMNS = 21;  // font 6x8 trên màn 128 px

Adafruit_SSD1306 oled(config::OLED_WIDTH, config::OLED_HEIGHT, &Wire, -1);
bool ready = false;
char shown[LINES][COLUMNS + 1] = {};

// Dòng 0 là tiêu đề, có vạch kẻ bên dưới; các dòng sau cách nhau 12 px
int16_t lineY(uint8_t row) { return row == 0 ? 0 : 2 + row * 12; }

// Chỉ vẽ lại khi nội dung thay đổi, vì mỗi lần gửi cả màn hình qua I2C mất
// vài chục ms
void draw(char lines[LINES][COLUMNS + 1]) {
  if (!ready) return;
  if (memcmp(lines, shown, sizeof(shown)) == 0) return;
  memcpy(shown, lines, sizeof(shown));

  oled.clearDisplay();
  for (uint8_t row = 0; row < LINES; row++) {
    oled.setCursor(0, lineY(row));
    oled.print(lines[row]);
  }
  oled.drawFastHLine(0, 10, config::OLED_WIDTH, SSD1306_WHITE);
  oled.display();
}

}  // namespace

void begin() {
  Wire.begin(config::PIN_SDA, config::PIN_SCL);
  ready = oled.begin(SSD1306_SWITCHCAPVCC, config::OLED_ADDRESS);
  if (!ready) {
    Serial.println("Khong tim thay OLED, kiem tra day SDA/SCL va dia chi I2C");
    return;
  }
  oled.setTextSize(1);
  oled.setTextColor(SSD1306_WHITE);

  char lines[LINES][COLUMNS + 1] = {"SMART BARN", "", "Nhom 1"};
  draw(lines);
}

void show(const View& v) {
  char lines[LINES][COLUMNS + 1] = {};

  snprintf(lines[0], sizeof(lines[0]), "%-13s%8s", "SMART BARN",
           v.manual ? "THU CONG" : "TU DONG");

  if (v.tempValid) {
    snprintf(lines[1], sizeof(lines[1]), "Nhiet: %.1f C", v.temperature);
  } else {
    snprintf(lines[1], sizeof(lines[1]), "Nhiet: LOI");
  }

  if (v.gasValid) {
    snprintf(lines[2], sizeof(lines[2]), "Khi  : %d%s", v.gas,
             v.polluted ? " O NHIEM" : "");
  } else {
    snprintf(lines[2], sizeof(lines[2]), "Khi  : lam nong...");
  }

  snprintf(lines[3], sizeof(lines[3]), "Den  : %u%%", v.heater);
  snprintf(lines[4], sizeof(lines[4]), "Quat : %u%%", v.fan);

  draw(lines);
}

}  // namespace display
