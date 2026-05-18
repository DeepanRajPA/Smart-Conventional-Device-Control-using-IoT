#define BLYNK_TEMPLATE_ID   "TMPL3R12_LCcq"
#define BLYNK_TEMPLATE_NAME "Smart energy meter with IoT"
#define BLYNK_AUTH_TOKEN    "bRrMIYxTTkFAx7Uu6RZrjDeOh_COX6WJ"

#include <WiFi.h>
#include <BlynkSimpleEsp32.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <ZMPT101B.h>

// WiFi credentials
char ssid[] = "Harshan";
char pass[] = "harsha06";

// Pin definitions
#define OLED_SDA   8
#define OLED_SCL   9
#define VOLT_PIN   1
#define CURR_PIN   2
#define RELAY_PIN  4      // Relay IN pin → GPIO 4

 // OLED settings
 #define SCREEN_WIDTH  128
 #define SCREEN_HEIGHT  64
 #define OLED_RESET     -1
 Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

 // Voltage sensor
 ZMPT101B voltageSensor(VOLT_PIN, 50.0);
 #define SENSITIVITY 500.0f

 // ACS712 (30A version)
 float zero_current;

 // Relay state
 bool relayState = false;

  BlynkTimer timer;

  // Blynk V3 handler (Switch widget) 
  BLYNK_WRITE(V3) {
  relayState = param.asInt();          // 1 = ON, 0 = OFF

  // FQC3F-05VDC-C is active-HIGH (coil energises on HIGH)
  digitalWrite(RELAY_PIN, relayState ? LOW : HIGH);
  // Update relay status on OLED immediately
  display.clearDisplay();
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.print("Relay: ");
  display.println(relayState ? "ON " : "OFF");
  display.display();
  }

  //  Setup 
  void setup() {
  analogReadResolution(12);
  Serial.begin(115200);

  // Relay pin — default OFF
  pinMode(RELAY_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, LOW);

  // Connect WiFi + Blynk
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);

  // OLED init
  Wire.begin(OLED_SDA, OLED_SCL);
  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);

  // Voltage sensor sensitivity
  voltageSensor.setSensitivity(SENSITIVITY);

  // ACS712 zero-current calibration
  float sum = 0;
  for (int i = 0; i < 1000; i++) {
    sum += analogRead(CURR_PIN);
    delayMicroseconds(50);
  }
  zero_current = sum / 1000.0;
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.println("System Started");
  display.display();
  delay(2000);
  // Sync relay switch state from Blynk server on reconnect
  Blynk.syncVirtual(V3);
  // Run sendData every 1 second
  timer.setInterval(1000L, sendData);
  }
  // Current reading (RMS, mA) 
  float readCurrentRaw() {
  float sumSquares = 0;
  for (int i = 0; i < 500; i++) {
    float adc     = analogRead(CURR_PIN);
    float voltage = (adc - zero_current) * (3.3f / 4095.0f);
    float current = voltage / 0.066f;   // 30 A version: 66 mV/A
    sumSquares   += current * current;
    delayMicroseconds(200);
  }
  float rmsCurrent = sqrt(sumSquares / 500.0f);
  return rmsCurrent * 1000.0f;          // convert to mA
}
//  Send sensor data to Blynk + update OLED 
void sendData() {
  float voltage = voltageSensor.getRmsVoltage();
  float current = readCurrentRaw();

  if (current < 10.0f) current = 0.0f;
  if (voltage < 10.0f) voltage = 0.0f;
  // Blynk virtual pins
  Blynk.virtualWrite(V0, voltage);
  Blynk.virtualWrite(V1, current);
  // OLED layout
  display.clearDisplay();
  // Row 1 — relay status (small text)
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.print("Relay: ");
  display.println(relayState ? "ON " : "OFF");
  // Row 2 — voltage (large)
  display.setTextSize(2);
  display.setCursor(0, 14);
  display.print(voltage, 1);
  display.setTextSize(1);
  display.setCursor(105, 22);
  display.print("V");
  // Row 3 — current (large)
  display.setTextSize(2);
  display.setCursor(0, 40);
  display.print(current, 0);
  display.setTextSize(1);
  display.setCursor(105, 48);
  display.print("mA");
  display.display();
}
// Loop 
void loop() {
  Blynk.run();
  timer.run();
}
