#include <WiFi.h>
#include <WiFiClient.h>

// Wokwi Virtual WiFi Credentials (Isko change nahi karna hai)
const char* ssid = "Wokwi-GUEST";
const char* password = "";

// Adafruit IO Credentials (Yahan apni details dalo)
const char* host = "io.adafruit.com";
const int httpPort = 80;
const char* ioUser = "YOUR_ADAFRUIT_USERNAME"; 
const char* ioKey = "YOUR_ADAFRUIT_IO_KEY";   

// Hardware Pin (diagram.json me humne D2 se connect kiya hai)
const int LED_PIN = 2; 

WiFiClient client;

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  Serial.print("Connecting to Virtual WiFi: ");
  Serial.println(ssid);
  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi Connected via Wokwi!");
}

void loop() {
  if (client.connect(host, httpPort)) {
    // Adafruit IO se last data fetch karne ke liye GET request
    client.print(String("GET /api/v2/") + ioUser + "/feeds/led/data/last HTTP/1.1\r\n" +
                 "Host: " + host + "\r\n" +
                 "X-AIO-Key: " + ioKey + "\r\n" +
                 "Connection: close\r\n\r\n");

    unsigned long timeout = millis();
    while (client.available() == 0) {
      if (millis() - timeout > 5000) {
        Serial.println(">>> Client Timeout !");
        client.stop();
        return;
      }
    }

    String response = client.readString();
    
    // Response check karke LED state change karna
    if (response.indexOf("\"value\":\"1\"") > 0) {
      digitalWrite(LED_PIN, HIGH); // Virtual LED ON
      Serial.println("Cloud Status: 1 -> LED turned ON");
    } else if (response.indexOf("\"value\":\"0\"") > 0) {
      digitalWrite(LED_PIN, LOW);  // Virtual LED OFF
      Serial.println("Cloud Status: 0 -> LED turned OFF");
    }
  } else {
    Serial.println("Adafruit IO Connection failed.");
  }

  delay(5000); // Har 5 second me check karega
}