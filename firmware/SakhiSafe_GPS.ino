gps:&#x20;
```
#include <ESP8266WiFi.h>
#include <ESP8266HTTPClient.h>
#include <WiFiClientSecureBearSSL.h>
#include <SoftwareSerial.h>
#include <TinyGPS++.h>

//    WIFI SETTINGS

const char* WIFI_SSID = "YOUR_WIFI_SSID";
const char* WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";

//    NTFY SETTINGS 

const char* NTFY_TOPIC = "YOUR_NTFY_TOPIC";

//    BUTTON SETTINGS

const int SOS_BUTTON = D5;

bool lastButtonState = HIGH;
bool stableButtonState = HIGH;

unsigned long lastDebounceTime = 0;
const unsigned long debounceDelay = 50;

unsigned long lastAlertTime = 0;
const unsigned long alertCooldown = 5000;

// =============== GPS SETTINGS ================

// GPS TX -> D6
// GPS RX -> D7

SoftwareSerial gpsSerial(D6, D7);
TinyGPSPlus gps;

// =============== HTTPS CLIENT =================

BearSSL::WiFiClientSecure secureClient;

// =============== GPS DATA READING =============

void readGPS() {
  while (gpsSerial.available()) {
    char c = gpsSerial.read();
    gps.encode(c);
  }
}

// =============== GPS DIAGNOSTICS ==============

void printGPSStatus() {

  Serial.println();
  Serial.println("========== GPS STATUS ==========");

  Serial.print("Characters received: ");
  Serial.println(gps.charsProcessed());

  Serial.print("Satellites detected: ");

  if (gps.satellites.isValid()) {
    Serial.println(gps.satellites.value());
  } else {
    Serial.println("Not available");
  }

  Serial.print("Location valid: ");
  Serial.println(gps.location.isValid() ? "YES" : "NO");

  Serial.print("GPS age (ms): ");

  if (gps.location.isValid()) {
    Serial.println(gps.location.age());
  } else {
    Serial.println("Not available");
  }

  if (gps.location.isValid()) {

    Serial.print("Latitude: ");
    Serial.println(gps.location.lat(), 6);

    Serial.print("Longitude: ");
    Serial.println(gps.location.lng(), 6);

  } else {
    Serial.println("Waiting for satellite fix...");
  }

  Serial.println("================================");
}

// =============== SEND SOS =====================

void sendSOSNotification() {

  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("WiFi disconnected. Reconnecting...");

    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

    unsigned long startTime = millis();

    while (WiFi.status() != WL_CONNECTED &&
           millis() - startTime < 15000) {
      readGPS();
      delay(10);
    }

    if (WiFi.status() != WL_CONNECTED) {
      Serial.println("WiFi reconnection failed.");
      return;
    }
  }

  HTTPClient https;

  secureClient.setInsecure();

  String url = "https://ntfy.sh/";
  url += NTFY_TOPIC;

  if (!https.begin(secureClient, url)) {
    Serial.println("HTTPS connection failed.");
    return;
  }

  https.addHeader("Content-Type", "text/plain; charset=utf-8");
  https.addHeader("Title", "SakhiSafe SOS Alert");
  https.addHeader("Priority", "urgent");
  https.addHeader("Tags", "rotating_light");

  String message;

  message = "SOS ALERT!\n";
  message += "Someone has activated the SakhiSafe emergency button.\n\n";

  // Check GPS validity and freshness

  if (gps.location.isValid() &&
      gps.location.age() < 10000) {

    double latitude = gps.location.lat();
    double longitude = gps.location.lng();

    Serial.println("GPS LOCATION FOUND!");

    Serial.print("Latitude: ");
    Serial.println(latitude, 6);

    Serial.print("Longitude: ");
    Serial.println(longitude, 6);

    message += "GPS LOCATION:\n";

    message += "Latitude: ";
    message += String(latitude, 6);

    message += "\nLongitude: ";
    message += String(longitude, 6);

    message += "\n\nGoogle Maps:\n";

    message += "https://www.google.com/maps?q=";
    message += String(latitude, 6);
    message += ",";
    message += String(longitude, 6);

  } else {

    Serial.println("GPS LOCATION UNAVAILABLE.");

    message += "GPS location is currently unavailable.";
  }

  int httpCode = https.POST(message);

  Serial.print("ntfy HTTP response: ");
  Serial.println(httpCode);

  if (httpCode >= 200 && httpCode < 300) {
    Serial.println("SOS NOTIFICATION SENT SUCCESSFULLY!");
  } else {
    Serial.println("Notification failed.");
    Serial.println(https.getString());
  }

  https.end();
}

// =============== SETUP ========================

void setup() {

  Serial.begin(115200);

  gpsSerial.begin(9600);

  pinMode(SOS_BUTTON, INPUT_PULLUP);

  Serial.println();
  Serial.println("================================");
  Serial.println("       SAKHISAFE SYSTEM");
  Serial.println("================================");

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  Serial.print("Connecting to WiFi");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println();
  Serial.println("WiFi connected!");

  Serial.print("IP address: ");
  Serial.println(WiFi.localIP());

  Serial.println("GPS initializing...");
  Serial.println("Take the device outdoors for GPS testing.");

  Serial.println("SakhiSafe is READY!");
}

// =============== MAIN LOOP ====================

void loop() {

  // Continuously read GPS data
  readGPS();

  // Print GPS diagnostics every 2 seconds
  static unsigned long lastGPSCheck = 0;

  if (millis() - lastGPSCheck >= 2000) {
    lastGPSCheck = millis();
    printGPSStatus();
  }

  // Read SOS button
  bool reading = digitalRead(SOS_BUTTON);

  if (reading != lastButtonState) {
    lastDebounceTime = millis();
  }

  if (millis() - lastDebounceTime > debounceDelay) {

    if (reading != stableButtonState) {

      stableButtonState = reading;

      // INPUT_PULLUP: LOW means pressed

      if (stableButtonState == LOW &&
          (lastAlertTime == 0 ||
           millis() - lastAlertTime >= alertCooldown)) {

        lastAlertTime = millis();

        Serial.println();
        Serial.println("SOS BUTTON PRESSED!");

        sendSOSNotification();
      }
    }
  }

  lastButtonState = reading;
}
```
