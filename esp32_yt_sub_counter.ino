
#include <WiFi.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include <MD_Parola.h>
#include <MD_MAX72xx.h>
#include <SPI.h>

// FILL IN YOUR CREDENTIALS / UZUPEŁNIJ SWOJE DANE

const char* ssid = "YOUR_WIFI_SSID";          // Wi-Fi network name / Nazwa sieci Wi-Fi
const char* pass = "YOUR_WIFI_PASSWORD";      // Wi-Fi password / Hasło do Wi-Fi
const String apiKey = "YOUR_YOUTUBE_API_KEY"; // YouTube Data API v3 key / Klucz YouTube API v3
const String channelId = "YOUR_CHANNEL_ID";   // YouTube channel ID / ID kanału YouTube

MD_Parola disp = MD_Parola(MD_MAX72XX::FC16_HW, 5, 4);
unsigned long lastCheck = 0;

uint8_t yt_logo[] = { 4, 0x7E, 0x3C, 0x18, 0x00 }; 

void setup() {
  Serial.begin(115200);
  delay(1000);

  disp.begin();
  disp.setIntensity(2);           
  disp.setTextAlignment(PA_LEFT); 
  disp.addChar('$', yt_logo);
  
  disp.displayClear();
  disp.print("WIFI");

  WiFi.begin(ssid, pass);
  while (WiFi.status() != WL_CONNECTED) {
    disp.displayAnimate();
    delay(500);
  }
  
  disp.displayClear();
  disp.print("OK");
  delay(1000);
  
  getSubs();
}

void loop() {
  disp.displayAnimate();

  if (millis() - lastCheck > 10000) {
    getSubs();
    lastCheck = millis();
  }
}

void getSubs() {
  if (WiFi.status() == WL_CONNECTED) {
    HTTPClient http;
    String url = "https://www.googleapis.com/youtube/v3/channels?part=statistics&id=" + channelId + "&key=" + apiKey;
    http.begin(url);
    
    if (http.GET() == 200) {
      String payload = http.getString();
      JsonDocument doc; 
      
      if (deserializeJson(doc, payload) == DeserializationError::Ok) {
        String subs = doc["items"][0]["statistics"]["subscriberCount"].as<String>();
        
        String message = "";
        if (subs.toInt() > 9999) {
          message = subs;        
        } else {
          message = "$" + subs;  
        }
        
        disp.displayClear();
        disp.print(message.c_str());
      }
    } else {
      disp.displayClear();
      disp.print("ERR");
    }
    http.end();
  }
}