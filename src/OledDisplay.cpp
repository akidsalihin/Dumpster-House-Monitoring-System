#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_SSD1306.h>
#include "OledDisplay.h"

namespace OledDisplay {
    // oled configuration
    static const int SCREEN_WIDTH = 128;
    static const int SCREEN_HEIGHT = 64;
    static const int ADDRESS = 0x3C;
    static const int TEXT_SIZE = 1;
    static Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

    // for text display usage
    static const char* textGasIndex = "0";
    static int textGasValue = 0;
    static int textTrashLevel = 0;

    // initialize oled display
    void init() {
        display.begin(SSD1306_SWITCHCAPVCC, ADDRESS);
        display.clearDisplay();
        display.setTextSize(TEXT_SIZE);
        display.setTextColor(SSD1306_WHITE);
        display.display();
    }

    // setter for gas index display
    void setTextGasIndex(const char* text) {
        textGasIndex = text;
    }

    // setter for gas vale display
    void setTextGasValue(int value) {
        textGasValue = value;
    }

    // setter for trash level display
    void setTextTrashLevel(int value) {
        textTrashLevel = value;
    }

    // update oled with custom format
    void update() {
        display.clearDisplay();

        // ===== GAS SECTION =====
        display.setCursor(0, 0);
        display.print("Gas");

        // Gas icon (circle)
        display.drawCircle(50, 8, 4, SSD1306_WHITE);

        // Gas percentage text
        display.setCursor(70, 0);
        display.printf("%d%%", textGasValue);

        // Gas bar
        int gasBarWidth = map(textGasValue, 0, 100, 0, SCREEN_WIDTH - 10);
        display.drawRect(5, 16, SCREEN_WIDTH - 10, 8, SSD1306_WHITE);
        display.fillRect(5, 16, gasBarWidth, 8, SSD1306_WHITE);

        // Gas index label
        display.setCursor(0, 26);
        display.printf("Status: %s", textGasIndex);

        // ===== TRASH SECTION =====
        display.setCursor(0, 40);
        display.print("Trash");

        // Trash icon (simple box)
        display.drawRect(50, 38, 8, 8, SSD1306_WHITE);

        // Trash percentage text
        display.setCursor(70, 40);
        display.printf("%d%%", textTrashLevel);

        // Trash bar
        int trashBarWidth = map(textTrashLevel, 0, 100, 0, SCREEN_WIDTH - 10);
        display.drawRect(5, 54, SCREEN_WIDTH - 10, 8, SSD1306_WHITE);
        display.fillRect(5, 54, trashBarWidth, 8, SSD1306_WHITE);

        display.display();
    }
}