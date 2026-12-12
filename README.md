# Sieciowy licznik subskrypcji YouTube (ESP32) | YouTube Subscriber Counter

[🇵🇱 Polski](#wersja-polska) · [🇬🇧 English](#english-version)

![YouTube Subscriber Counter](preview.jpg)

---

## Wersja polska

Prosty licznik subskrypcji YouTube postawiony na **ESP32** i matrycy LED **MAX7219 (4 moduły 8×8)**. Urządzenie łączy się z domowym Wi-Fi (albo hotspotem z telefonu), co 10 sekund odpytuje YouTube Data API v3 i wyświetla aktualną liczbę subskrybentów. Całość siedzi w autorskiej obudowie z druku 3D z przodem z przezroczystej pleksi (3 mm).

### Jak to działa
* Po uruchomieniu ESP32 łączy się z siecią Wi-Fi (`WIFI` -> `OK`) i pobiera statystyki kanału przez HTTP GET.
* Odpowiedź JSON jest parsowana przez bibliotekę `ArduinoJson`.
* Do `9999` subskrypcji obok liczby wyświetla się mała ikona play (zdefiniowana jako własny znak pod `$`). Powyżej tej wartości ikona znika, żeby na 32 kolumnach matrycy zmieściło się 5 i więcej cyfr.
* W razie braku połączenia albo błędu z API na ekranie pojawia się komunikat `ERR`.

### Części
* **Mikrokontroler:** ESP32 DevKit
* **Wyświetlacz:** moduł matrycowy LED MAX7219 4w1 (`FC16_HW`)
* **Połączenia:** 5 przewodów stykowych żeńsko-żeńskich
* **Zasilanie:** 5 V (USB)
* **Obudowa:** wydruk 3D (PLA+) + front z pleksi 3 mm

### Podłączenie (ESP32 ↔ MAX7219)

| MAX7219 | ESP32 | Opis |
| :--- | :--- | :--- |
| **VCC** | **VN (5V)** | Zasilanie 5 V |
| **GND** | **GND** | Masa |
| **DIN** | **D23 (GPIO23)** | SPI MOSI (dane) |
| **CS** | **D5 (GPIO5)** | SPI Chip Select |
| **CLK** | **D18 (GPIO18)** | SPI Clock (zegar) |

### Biblioteki (Arduino IDE)
Do skompilowania szkicu potrzebne są trzy biblioteki z Menedżera bibliotek:
* `ArduinoJson` (wersja 7.x)
* `MD_Parola`
* `MD_MAX72xx`

*(Pozostałe: `WiFi.h`, `HTTPClient.h` i `SPI.h` są już w pakiecie płytek ESP32).*

### Uruchomienie
1. Pobierz pliki z repozytorium i otwórz szkic `.ino` w **Arduino IDE** (z zainstalowaną obsługą ESP32).
2. Wygeneruj klucz do **YouTube Data API v3** w [Google Cloud Console](https://console.cloud.google.com/) i skopiuj swoje **Channel ID**.
3. Wpisz swoje dane na początku kodu:
   ```cpp
   const char* ssid = "TWOJA_NAZWA_WIFI";
   const char* pass = "TWOJE_HASLO_WIFI";
   const String apiKey = "TWOJ_KLUCZ_API";
   const String channelId = "TWOJE_ID_KANALU";
   ```
4. Wybierz płytkę ESP32, odpowiedni port COM i wgraj program.

---

## English Version

A real-time YouTube subscriber counter built with an **ESP32** and a **MAX7219 4-in-1 LED dot-matrix display** (32×8). The board connects to a Wi-Fi network (or a phone hotspot), polls the YouTube Data API v3 every 10 seconds, and shows the live subscriber count. Everything is housed in a custom 3D-printed enclosure with a 3 mm clear acrylic front panel.

### How it works
* On boot, the ESP32 connects to Wi-Fi (`WIFI` -> `OK`) and fetches channel statistics via HTTP GET.
* The JSON payload is parsed using `ArduinoJson`.
* Up to `9999` subscribers, a custom play icon (mapped to `$`) is shown next to the number. Above `9999`, the icon is dropped so 5+ digits fit comfortably across the 32 LED columns.
* If the request fails or the API returns an error, the display shows `ERR`.

### Bill of Materials (BOM)
* **Microcontroller:** ESP32 DevKit
* **Display:** MAX7219 4-in-1 LED dot-matrix module (`FC16_HW`)
* **Wiring:** 5× female-to-female jumper wires
* **Power:** 5 V USB
* **Enclosure:** 3D-printed case (PLA+) + 3 mm clear plexiglass front cover

### Wiring (ESP32 ↔ MAX7219)

| MAX7219 | ESP32 | Function |
| :--- | :--- | :--- |
| **VCC** | **VN (5V)** | 5 V power |
| **GND** | **GND** | Ground |
| **DIN** | **D23 (GPIO23)** | SPI MOSI (Data) |
| **CS** | **D5 (GPIO5)** | SPI Chip Select |
| **CLK** | **D18 (GPIO18)** | SPI Clock |

### Required Libraries (Arduino IDE)
Install these three libraries via the Arduino Library Manager:
* `ArduinoJson` (v7.x)
* `MD_Parola`
* `MD_MAX72xx`

*(Built-in ESP32 core libraries: `WiFi.h`, `HTTPClient.h`, `SPI.h`).*

### Setup
1. Clone or download this repository and open the `.ino` sketch in **Arduino IDE** (with ESP32 board support installed).
2. Get a **YouTube Data API v3** key from [Google Cloud Console](https://console.cloud.google.com/) and copy your **Channel ID**.
3. Fill in your credentials at the top of the sketch:
   ```cpp
   const char* ssid = "YOUR_WIFI_SSID";
   const char* pass = "YOUR_WIFI_PASSWORD";
   const String apiKey = "YOUR_YOUTUBE_API_KEY";
   const String channelId = "YOUR_CHANNEL_ID";
   ```
4. Select your ESP32 board and COM port, then upload the code.

---

## Licencja / License
MIT