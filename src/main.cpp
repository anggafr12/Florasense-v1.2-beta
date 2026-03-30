#include <Arduino.h>
#include "sensors.h"
#include "display.h"
#include "animasi.h"
#include <WiFi.h>
#include <WebServer.h>
#include <Preferences.h>
#include <Firebase_ESP_Client.h>
#include <addons/TokenHelper.h>
#include <addons/RTDBHelper.h>

// Variabel
bool pumpStatus = false;

// Konfigurasi Firebase
#define FIREBASE_HOST "https://iot-florasense-default-rtdb.asia-southeast1.firebasedatabase.app/"
#define FIREBASE_AUTH "AIzaSyBPnlHWbKTCjdHGBEwBgXU9nzrpi6Dk94o"

FirebaseData firebaseData;
FirebaseJson firebaseJson;
FirebaseConfig firebaseConfig;
FirebaseAuth firebaseAuth;

// WiFi
WebServer server(80); 
Preferences preferences;
const char* ap_ssid = "Florasense Wifi"; 
const char* ap_password = "12345678";

// Fungsi deklarasi
void startWiFi();
void handleRoot();
void handleSubmit();
void sendDataToFirebase(int ldrPercent, int waterLevelPercent, int soilMoisturePercent);

void setup() {
    Serial.begin(115200);
    initializeDisplay();

    // Menampilkan nama AP dan password di OLED
    displayWiFiInfo(ap_ssid, ap_password);

    // Mulai WiFi
    startWiFi();

    // Inisialisasi sensor
    initializeSensors();

}

void loop() {
    // Logika server WiFi dalam mode AP
    server.handleClient();

    // Membaca data sensor
    SensorData data = readSensorValues();
    int ldrPercent = map(data.ldrValue, 4095, 0, 0, 100);
    int waterLevelPercent = map(data.waterLevelValue, 200, 1800, 0, 100);
    int soilMoisturePercent = map(data.soilMoistureValue, 2250, 850, 0, 100);

    // Menampilkan data sensor
    displaySensorData(ldrPercent, waterLevelPercent, soilMoisturePercent, pumpStatus);

    // Mengirimkan data ke Firebase
    sendDataToFirebase(ldrPercent, waterLevelPercent, soilMoisturePercent);

    // Menampilkan animasi saat kondisi tertentu
    while (waterLevelPercent < 10) {
        oled_display_animation_airhabis();
        delay(100);
        data = readSensorValues();
        waterLevelPercent = map(data.waterLevelValue, 200, 2000, 0, 100);
    }

    while (ldrPercent > 35) {
        oled_display_animation_panas();
        delay(100);
        data = readSensorValues();
        ldrPercent = map(data.ldrValue, 4095, 0, 0, 100);
    }

    // Logika kontrol pompa
    if (digitalRead(ACTION_BUTTON) == LOW || soilMoisturePercent < 50) {
        digitalWrite(PUMP_PIN, HIGH);
        pumpStatus = true;
    } else {
        digitalWrite(PUMP_PIN, LOW);
        pumpStatus = false;
    }

    delay(1000);
}

void startWiFi() {
    preferences.begin("WiFiCreds", false);
    String savedSSID = preferences.getString("ssid", "");
    String savedPassword = preferences.getString("password", "");

    if (savedSSID != "" && savedPassword != "") {
        WiFi.begin(savedSSID.c_str(), savedPassword.c_str());
        Serial.println("Menghubungkan ke WiFi...");

        unsigned long startAttemptTime = millis();

        while (WiFi.status() != WL_CONNECTED) {
            displayConnectingWiFi(savedSSID.c_str());
            delay(1000);
            Serial.print(".");

            if (millis() - startAttemptTime >= 10000) {
                Serial.println("\nGagal terhubung ke WiFi dalam 10 detik.");
                break;
            }
        }

        if (WiFi.status() == WL_CONNECTED) {
            Serial.println("\nTersambung ke WiFi!");
            displayWiFiConnected(savedSSID.c_str(), WiFi.localIP());
            firebaseConfig.api_key = FIREBASE_AUTH;
            firebaseConfig.database_url = FIREBASE_HOST;
            Firebase.signUp(&firebaseConfig, &firebaseAuth, "", "");
            firebaseConfig.token_status_callback = tokenStatusCallback;
            Firebase.begin(&firebaseConfig, &firebaseAuth);
            Firebase.reconnectWiFi(true);
            return;
        }
    }

    // Jika gagal atau belum ada koneksi WiFi, masuk ke mode AP
    WiFi.mode(WIFI_AP);
    WiFi.softAP(ap_ssid, ap_password);
    Serial.println("Gagal terhubung, masuk mode Access Point");

    // Tampilkan SSID dan password di OLED
    displayWiFiInfo(ap_ssid, ap_password);

    // Atur server untuk mode AP
    server.on("/", HTTP_GET, handleRoot);
    server.on("/submit", HTTP_POST, handleSubmit);
    server.begin();
}

void handleRoot() {
    String html = R"rawliteral(
    <!DOCTYPE html>
    <html lang="en">
    <head>
      <meta charset="UTF-8">
      <meta name="viewport" content="width=device-width, initial-scale=1.0">
      <title>WiFi Config</title>
      <style>
        body {
          font-family: Arial, sans-serif;
          background-color: #f4f4f9;
          margin: 0;
          padding: 0;
        }
        .container {
          max-width: 500px;
          margin: 50px auto;
          padding: 20px;
          background: #ffffff;
          border-radius: 10px;
          box-shadow: 0 4px 6px rgba(0, 0, 0, 0.1);
        }
        .header {
          text-align: center;
          margin-bottom: 20px;
        }
        .header h3 {
          color: #333;
          margin: 0;
        }
        form {
          display: flex;
          flex-direction: column;
        }
        label {
          margin-bottom: 5px;
          color: #555;
        }
        input[type="text"], input[type="password"] {
          padding: 10px;
          margin-bottom: 15px;
          border: 1px solid #ccc;
          border-radius: 5px;
          font-size: 16px;
        }
        button {
          padding: 10px;
          background-color: #007BFF;
          color: #fff;
          border: none;
          border-radius: 5px;
          font-size: 16px;
          cursor: pointer;
          transition: background-color 0.3s;
        }
        button:hover {
          background-color: #0056b3;
        }
        .footer {
          text-align: center;
          margin-top: 15px;
          color: #999;
          font-size: 14px;
        }
      </style>
    </head>
    <body>
      <div class="container">
        <div class="header">
          <h3>ESP32 WiFi Configuration</h3>
        </div>
        <form action="/submit" method="post">
          <label for="ssid">WiFi SSID</label>
          <input type="text" id="ssid" name="ssid" placeholder="Enter WiFi SSID" required>
          <label for="password">WiFi Password</label>
          <input type="password" id="password" name="password" placeholder="Enter WiFi Password" required>
          <button type="submit">Save & Connect</button>
        </form>
        <div class="footer">
          ESP32 IoT Project - 2025
        </div>
      </div>
    </body>
    </html>
    )rawliteral";

    server.send(200, "text/html", html);
}

void handleSubmit() {
    if (server.hasArg("ssid") && server.hasArg("password")) {
        String ssid = server.arg("ssid");
        String password = server.arg("password");

        preferences.putString("ssid", ssid);
        preferences.putString("password", password);

        server.send(200, "text/plain", "WiFi credentials received. Restart ESP32 to connect.");
        ESP.restart();
    } else {
        server.send(400, "text/plain", "SSID atau Password tidak ditemukan!");
    }
}

void sendDataToFirebase(int ldrPercent, int waterLevelPercent, int soilMoisturePercent) {
    if (WiFi.status() == WL_CONNECTED && Firebase.ready()) {
        firebaseJson.clear();  // Bersihkan FirebaseJson sebelum digunakan
        firebaseJson.set("lightIntensity", ldrPercent);
        firebaseJson.set("soilMoisture", soilMoisturePercent);
        firebaseJson.set("waterLevel", waterLevelPercent);

        // Menggunakan push untuk membuat key unik di dalam node "sensorData"
        if (Firebase.RTDB.pushJSON(&firebaseData, "/sensorData", &firebaseJson)) {
            Serial.println("Data berhasil dikirim ke Firebase dengan key unik.");
        } else {
            Serial.println("Gagal mengirim data ke Firebase.");
            Serial.println(firebaseData.errorReason());
        }
    } else {
        Serial.println("WiFi belum tersambung atau Firebase belum siap.");
    }
}

