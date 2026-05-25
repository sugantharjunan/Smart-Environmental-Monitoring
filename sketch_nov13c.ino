#include <SoftwareSerial.h>     // Library for SIM800L serial communication
#include <DHT.h>                // Library for DHT11 sensor
#include <Wire.h>               // I2C communication
#include <LiquidCrystal_I2C.h>  // Library for 16x2 LCD with I2C

// --- Pin Definitions ---
#define DHTPIN 2          // DHT11 connected to digital pin 2
#define DHTTYPE DHT11
#define MQ2_PIN A0        // MQ2 gas sensor on analog pin A0

// --- LCD Address (0x27 or 0x3F based on module) ---
LiquidCrystal_I2C lcd(0x27, 16, 2);

// --- Initialize DHT and GSM Serial ---
DHT dht(DHTPIN, DHTTYPE);
SoftwareSerial mySerial(7, 6);  // SIM800L RX = 7, TX = 6

String senderNumber = "";       // To store SMS sender number

void setup() {
  Serial.begin(9600);    // Serial communication with ESP8266
  mySerial.begin(9600);  // Serial communication with SIM800L
  dht.begin();           // Start DHT sensor

  // LCD Initialization
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("System Initial...");
  lcd.setCursor(0, 1);
  lcd.print("Please Wait...");
  delay(2000);
  lcd.clear();

  // GSM Initialization with AT Commands
  mySerial.println("AT");               // Test command
  delay(1000);
  mySerial.println("AT+CMGF=1");        // Set SMS to text mode
  delay(1000);
  mySerial.println("AT+CNMI=1,2,0,0,0");// Enable new SMS notification
  delay(1000);
  mySerial.println("AT+CLIP=1");        // Enable caller ID
  delay(1000);

  lcd.print("System Ready");
  lcd.setCursor(0, 1);
  lcd.print("Waiting...");
  Serial.println("System Ready — waiting for SMS, call, or data transmission...");
}

void loop() {
  // --- Check for GSM Responses ---
  if (mySerial.available()) {
    String response = mySerial.readString();
    Serial.println(response);

    // Check for incoming call
    if (response.indexOf("+CLIP:") != -1) {
      String callerNumber = extractNumber(response);
      lcd.clear();
      lcd.print("Call from:");
      lcd.setCursor(0, 1);
      lcd.print(callerNumber);
      SendCallReply(callerNumber);   // Send SMS reply
      delay(3000);
    }

    // Check for incoming SMS
    if (response.indexOf("+CMT:") != -1) {
      senderNumber = extractNumber(response);
      lcd.clear();
      lcd.print("SMS from:");
      lcd.setCursor(0, 1);
      lcd.print(senderNumber);
      // If message contains "status"
      if (response.indexOf("status") != -1 || response.indexOf("STATUS") != -1) {
        SendStatusReply(senderNumber);
        lcd.clear();
        lcd.print("Sending Status...");
        delay(3000);
      }
    }
  }

  // --- Read Sensor Values ---
  float temp = dht.readTemperature();      // °C
  float hum = dht.readHumidity();          // %
  int gasValue = analogRead(MQ2_PIN);      // 0–1023
  float gasPPM = (gasValue / 1023.0) * 100.0;  // Convert to 0–100 ppm

  // --- Send data to ESP8266 with start & end markers ---
  String msg = "Temperature:" + String(temp, 1) + ",Humidity:" + String(hum, 1) + ",Gas:" + String(gasPPM, 1);
  Serial.print("<");
  Serial.print(msg);
  Serial.println(">");

  // --- Display on LCD ---
  lcd.setCursor(0, 0);
  lcd.print("T:");
  lcd.print(temp, 1);
  lcd.print("C H:");
  lcd.print(hum, 1);
  lcd.print("% ");
  lcd.setCursor(0, 1);
  lcd.print("Gas:");
  lcd.print(gasPPM, 1);
  lcd.print(" PPM ");
  delay(2000);
}

// --- Extract phone number from GSM response ---
String extractNumber(String msg) {
  int startIndex = msg.indexOf("\"") + 1;
  int endIndex = msg.indexOf("\"", startIndex);
  if (startIndex > 0 && endIndex > startIndex)
    return msg.substring(startIndex, endIndex);
  else
    return "+0000000000";
}

// --- Send SMS reply when user sends "STATUS" ---
void SendStatusReply(String number) {
  float temp = dht.readTemperature();
  float hum = dht.readHumidity();
  int gasValue = analogRead(MQ2_PIN);
  float gasPPM = (gasValue / 1023.0) * 100.0;

  // Message format
  String msg = "SMART HOME ENVIRONMENTAL SENSOR ALERT SYSTEM\n";
  msg += "-----------------------------\n";
  msg += "Temperature: " + String(temp, 1) + "C\n";
  msg += "Humidity: " + String(hum, 1) + "%\n";
  msg += "Gas: " + String(gasPPM, 1) + " ppm";

  mySerial.println("AT+CMGF=1");
  delay(500);
  mySerial.print("AT+CMGS=\"");
  mySerial.print(number);
  mySerial.println("\"");
  delay(500);
  mySerial.println(msg);
  mySerial.write(26);   // End message (Ctrl+Z)
  delay(2000);

  lcd.clear();
  lcd.print("SMS Sent To:");
  lcd.setCursor(0, 1);
  lcd.print(number);
  delay(2000);
}

// --- Auto SMS reply on Call ---
void SendCallReply(String number) {
  float temp = dht.readTemperature();
  float hum = dht.readHumidity();
  int gasValue = analogRead(MQ2_PIN);
  float gasPPM = (gasValue / 1023.0) * 100.0;

  String msg = "SMART HOME ENVIRONMENTAL SENSOR ALERT SYSTEM\n";
  msg += "-----------------------------\n";
  msg += "Temperature: " + String(temp, 1) + "C\n";
  msg += "Humidity: " + String(hum, 1) + "%\n";
  msg += "Gas: " + String(gasPPM, 1) + " ppm";

  mySerial.println("AT+CMGF=1");
  delay(500);
  mySerial.print("AT+CMGS=\"");
  mySerial.print(number);
  mySerial.println("\"");
  delay(500);
  mySerial.println(msg);
  mySerial.write(26);
  delay(2000);

  lcd.clear();
  lcd.print("Call Reply Sent");
  lcd.setCursor(0, 1);
  lcd.print(number);
  delay(2000);
}
