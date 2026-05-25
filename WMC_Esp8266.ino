#include <ESP8266WiFi.h>
#include <WiFiClient.h>

// --- WiFi & ThingSpeak Details ---
const char* ssid = "project";         // 🔹 Change this
const char* password = "12345678"; // 🔹 Change this
const char* server = "api.thingspeak.com";
String apiKey = "PDCMKBKO0B53YJDU"; // 🔹 Replace with your key

// --- Timing Settings ---
unsigned long previousMillis = 0;
const long uploadInterval = 20000; // 20 seconds between uploads (ThingSpeak min = 15s)

// --- Variables ---
String inputString = "";
bool dataReceived = false;

WiFiClient client;

void setup() {
  Serial.begin(9600);  // Communication with Arduino
  WiFi.begin(ssid, password);

  Serial.println("\nConnecting to WiFi...");
  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    Serial.print(".");
  }
  Serial.println("\nWiFi Connected!");
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());
}

void loop() {
  // --- Receive Serial Data from Arduino ---
  while (Serial.available()) {
    char c = Serial.read();
    if (c == '<') {       // Start marker
      inputString = "";
      dataReceived = false;
    } else if (c == '>') { // End marker
      dataReceived = true;
      break;
    } else {
      inputString += c;
    }
  }

  // --- If valid data received ---
  if (dataReceived) {
    Serial.println("Received: " + inputString);
    dataReceived = false;
    sendToThingSpeak(inputString);
  }

  delay(100); // Small delay for stability
}

// --- Function: Send Parsed Data to ThingSpeak ---
void sendToThingSpeak(String data) {
  // Parse the data: Temperature:xx,Humidity:yy,Gas:zz
  float temperature = getValue(data, "Temperature:", ",Humidity:");
  float humidity = getValue(data, "Humidity:", ",Gas:");
  float gas = getValue(data, "Gas:", "");

  // Debug
  Serial.println("Parsed Values:");
  Serial.print("Temperature = "); Serial.println(temperature);
  Serial.print("Humidity = "); Serial.println(humidity);
  Serial.print("Gas = "); Serial.println(gas);

  // --- Delay between uploads ---
  static unsigned long lastUpload = 0;
  if (millis() - lastUpload < uploadInterval) return;
  lastUpload = millis();

  // --- Send to ThingSpeak ---
  if (client.connect(server, 80)) {
    String url = "/update?api_key=" + apiKey +
                 "&field1=" + String(temperature, 1) +
                 "&field2=" + String(humidity, 1) +
                 "&field3=" + String(gas, 1);

    Serial.println("Uploading to ThingSpeak...");
    client.print(String("GET ") + url + " HTTP/1.1\r\n" +
                 "Host: " + server + "\r\n" +
                 "Connection: close\r\n\r\n");

    delay(1500);  // Allow server to respond
    while (client.available()) {
      String line = client.readStringUntil('\r');
      Serial.print(line);
    }

    client.stop();
    Serial.println("\n✅ Data Uploaded to ThingSpeak Successfully!\n");
  } else {
    Serial.println("❌ Connection Failed. Retrying...");
  }
}

// --- Helper Function: Extract Value Between Keywords ---
float getValue(String data, String start, String end) {
  int startIndex = data.indexOf(start);
  if (startIndex == -1) return 0;
  startIndex += start.length();

  int endIndex = (end == "") ? data.length() : data.indexOf(end, startIndex);
  if (endIndex == -1) endIndex = data.length();

  String valueStr = data.substring(startIndex, endIndex);
  valueStr.trim();
  return valueStr.toFloat();
}
