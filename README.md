# Smart Energy Meter with IoT-based Remote Appliance Control

A comprehensive IoT system designed to monitor electrical parameters and enable efficient load management through local and remote interfaces using ESP32 microcontroller.

## 📋 System Overview

The system monitors electrical parameters and enables efficient load management through both local and remote interfaces. It integrates sensing, processing, communication, and control modules into a unified system. Voltage and current signals are continuously acquired, processed by the ESP32, and displayed locally for real-time observation while simultaneously transmitting data to a cloud platform (Blynk) for remote monitoring and control via mobile application.

## 🛠️ Hardware Architecture

### ESP32 Microcontroller
- Dual-core 32-bit processor (240 MHz)
- Built-in Wi-Fi (802.11 b/g/n) and Bluetooth
- 12-bit ADC with multiple input channels
- Central processing unit handling sensor data, RMS calculations, display control, and relay operation

### ZMPT101B AC Voltage Sensor
- Precision voltage transformer-based sensor
- Measures 0-250V AC (50Hz mains frequency)
- Output connected to GPIO 1
- Sensitivity configured at 500.0 for accurate voltage scaling

### ACS712 Current Sensor (30A)
- Hall effect-based linear current sensor
- Sensitivity: 66 mV per ampere
- Output connected to GPIO 2
- Runtime calibration with 1000-sample averaging for zero-current offset compensation

### SSD1306 OLED Display (0.96")
- 128×64 monochrome display
- I2C communication (Address: 0x3C)
- Connected to GPIO 8 (SDA) and GPIO 9 (SCL)
- Displays real-time voltage and current values
- Refreshed every second

### Relay Module (5V Single Channel)
- Electromechanical interface for AC load control
- Optocoupler isolation protecting the ESP32
- GPIO 4 control pin for relay switching
- Enables remote on/off control via Blynk application

### Power Supply
- 5V DC regulated supply
- Onboard ESP32 regulator steps down to 3.3V
- Common ground across all modules
- 3.3V and 5V distribution for sensors and relay

## 💻 Firmware Implementation

### Key Features
- **Blynk Integration**: Cloud connectivity with template authentication
- **Non-blocking Design**: Uses BlynkTimer for real-time responsiveness
- **RMS Calculation**: Accurate AC voltage and current measurement
  - 500 ADC samples over 100ms window for current
  - Voltage calculation using sensor library
- **Runtime Calibration**: Automatic zero-offset compensation at startup
- **Remote Control**: BLYNK_WRITE(V3) callback for relay switching
- **Local Display**: OLED updates synchronized with data acquisition

### ADC Configuration
- 12-bit resolution (4096 discrete levels)
- Noise filtering thresholds applied
- Periodic data transmission via virtual pins

### Control Logic
- Active-LOW logic for relay operation
- Instantaneous OLED feedback on relay state changes
- Continuous loop maintaining Blynk connection and timer execution

## 📊 System Workflow

1. **Data Acquisition**: Samples voltage and current every second
2. **Processing**: Computes RMS values and applies calibration
3. **Local Display**: Shows real-time values on OLED
4. **Cloud Transmission**: Sends data to Blynk platform
5. **Remote Control**: Processes user commands from mobile app to control relay
6. **Load Management**: Switches AC appliances on/off as commanded

## 🔌 Pin Configuration

| Component | GPIO Pin |
|-----------|----------|
| Voltage Sensor | GPIO 1 |
| Current Sensor | GPIO 2 |
| Relay Control | GPIO 4 |
| OLED SDA | GPIO 8 |
| OLED SCL | GPIO 9 |

## 📦 Required Libraries

- WiFi.h
- BlynkSimpleEsp32.h
- Wire.h (I2C)
- Adafruit_GFX.h
- Adafruit_SSD1306.h
- ZMPT101B.h

## 🔧 Configuration

1. Set Blynk credentials:
   - `BLYNK_TEMPLATE_ID`
   - `BLYNK_TEMPLATE_NAME`
   - `BLYNK_AUTH_TOKEN`

2. Configure Wi-Fi credentials in firmware

3. Sensor calibration parameters:
   - ZMPT101B sensitivity: 500.0
   - ACS712 sensitivity: 0.066 V/A
   - Initial zero offset: 2048.0

## 📈 Applications

- Smart home energy management
- Industrial load monitoring
- Remote appliance control
- Real-time electrical parameter tracking
- Efficient power consumption analysis

## 👨‍💻 Author

**DeepanRajPA**

---

For issues, questions, or contributions, please use the GitHub issues section.
