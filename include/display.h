#ifndef DISPLAY_H
#define DISPLAY_H

#include <U8g2lib.h>

// Initialize display
void initializeDisplay();
void displaySensorData(int ldrPercent, int waterLevelPercent, int soilMoisturePercent, bool pumpStatus);
// Display WiFi information in Access Point mode
void displayWiFiInfo(const char* ssid, const char* password);

// Display message when connecting to WiFi
void displayConnectingWiFi(const char* ssid);

// Display message when WiFi is connected
void displayWiFiConnected(const char* ssid, IPAddress ip);

#endif
