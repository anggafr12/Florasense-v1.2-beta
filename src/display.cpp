#include "display.h"

// Inisialisasi OLED display
U8G2_SSD1306_128X64_NONAME_F_HW_I2C u8g2(U8G2_R0, /* reset=*/ U8X8_PIN_NONE);

void initializeDisplay() {
    u8g2.begin();
    u8g2.clearBuffer();
    u8g2.setFont(u8g2_font_ncenB08_tr);
    u8g2.drawStr(0, 10, "FLORASENSE");
    u8g2.drawStr(0, 35, "Dwi Angga F");
    u8g2.drawStr(0, 45, "21SA3046");
    u8g2.sendBuffer();
    delay(2000);
}

void displaySensorData(int ldrPercent, int waterLevelPercent, int soilMoisturePercent, bool pumpStatus) {
    u8g2.clearBuffer();
    u8g2.setFont(u8g2_font_ncenB08_tr);

    u8g2.setCursor(0, 10);
    u8g2.print("Florasense");

    u8g2.setCursor(0, 25);
    u8g2.print("LDR: ");
    u8g2.print(ldrPercent);
    u8g2.print("%");

    u8g2.setCursor(0, 35);
    u8g2.print("Water Level: ");
    u8g2.print(waterLevelPercent);
    u8g2.print("%");

    u8g2.setCursor(0, 45);
    u8g2.print("Soil Moisture: ");
    u8g2.print(soilMoisturePercent);
    u8g2.print("%");

    u8g2.setCursor(0, 55);
    u8g2.print("Pump: ");
    u8g2.print(pumpStatus ? "ON" : "OFF");

    u8g2.sendBuffer();
}

void displayWiFiInfo(const char* ssid, const char* password) {
    u8g2.clearBuffer();
    u8g2.setFont(u8g2_font_ncenB08_tr);

    u8g2.setCursor(0, 10);
    u8g2.print("AP Mode:");

    u8g2.setCursor(0, 25);
    u8g2.print("SSID: ");
    u8g2.print(ssid);

    u8g2.setCursor(0, 35);
    u8g2.print("Password: ");
    u8g2.print(password);

    u8g2.sendBuffer();
}

void displayConnectingWiFi(const char* ssid) {
    u8g2.clearBuffer();
    u8g2.setFont(u8g2_font_ncenB08_tr);

    u8g2.setCursor(0, 10);
    u8g2.print("Connecting to WiFi");

    u8g2.setCursor(0, 25);
    u8g2.print("SSID: ");
    u8g2.print(ssid);

    u8g2.sendBuffer();
}

void displayWiFiConnected(const char* ssid, IPAddress ip) {
    u8g2.clearBuffer();
    u8g2.setFont(u8g2_font_ncenB08_tr);

    u8g2.setCursor(0, 10);
    u8g2.print("WiFi Connected!");

    u8g2.setCursor(0, 25);
    u8g2.print("SSID: ");
    u8g2.print(ssid);

    u8g2.setCursor(0, 35);
    u8g2.print("IP: ");
    u8g2.print(ip);

    u8g2.sendBuffer();
}
