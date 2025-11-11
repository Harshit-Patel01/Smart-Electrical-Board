# ESP32 Smart Home Controller

Arduino firmware for ESP32 that controls smart home devices (lights, fans, sockets) via Firebase Realtime Database.

## 🎯 Features

- **WiFi Connectivity**: Connect to your home WiFi network
- **Firebase Integration**: Real-time database synchronization
- **GPIO Control**: Control 3 devices (LED, Fan, Socket) via GPIO pins
- **Stream Updates**: Continuous monitoring of Firebase database changes
- **Auto-Reconnect**: Automatic WiFi and Firebase reconnection
- **Serial Monitoring**: Debug output via serial interface

## 🔧 Hardware Requirements

- ESP32 Development Board
- 3x Relay Modules (for controlling AC devices)
- 3x GPIO pins (configurable)
- USB Cable for programming
- Power supply for ESP32 and relays

## 📌 Pin Configuration

```cpp
#define LED_PIN     4      // Light control
#define FAN_PIN     5      // Fan control
#define SOCKET_PIN  18     // Socket control
```

Change these values if using different GPIO pins.

## 🚀 Setup Instructions

### 1. Prerequisites

- Arduino IDE or PlatformIO
- ESP32 Board package installed
- USB driver for ESP32 (CP210x or CH340)

### 2. Firebase Project Setup

1. Go to [Firebase Console](https://console.firebase.google.com)
2. Create a new project
3. Enable Realtime Database
4. Get your database URL and API key
5. Create an authentication user (email/password)

### 3. Configure Credentials

Edit `src/main.cpp` and update these constants:

```cpp
// WiFi Configuration
#define WIFI_SSID       "YOUR_WIFI_SSID"
#define WIFI_PASSWORD   "YOUR_WIFI_PASSWORD"

// Firebase Configuration
#define FB_API_KEY      "YOUR_FIREBASE_API_KEY"
#define FB_DB_URL       "https://YOUR_PROJECT.firebasedatabase.app/"

// Firebase Authentication
#define USER_EMAIL      "esp32@yourproject.com"
#define USER_PASSWORD   "Password123"
```

### 4. Hardware Setup

1. **LED/Light Control (GPIO 4)**
   - Connect relay module to GPIO 4
   - Connect relay to light load

2. **Fan Control (GPIO 5)**
   - Connect relay module to GPIO 5
   - Connect relay to fan motor

3. **Socket Control (GPIO 18)**
   - Connect relay module to GPIO 18
   - Connect relay to power socket

### 5. Upload Firmware

#### Using Arduino IDE:
1. Select Tools > Board > ESP32
2. Select correct COM port
3. Click Upload button

#### Using PlatformIO:
```bash
pio run -t upload
```

### 6. Verify Operation

1. Open Serial Monitor (115200 baud)
2. Watch for WiFi connection message
3. Confirm Firebase connection
4. Check "Stream started successfully!" message

## 📊 Firebase Database Structure

Required database structure:

```json
{
  "led": {
    "state": "0"
  },
  "fan": {
    "state": "0"
  },
  "socket": {
    "state": "0"
  }
}
```

## 🔄 How It Works

1. **Startup**: ESP32 connects to WiFi
2. **Authentication**: Authenticates with Firebase
3. **Stream Initialization**: Begins listening to Firebase changes
4. **Stream Callback**: When database changes:
   - Receives the new state
   - Controls corresponding GPIO pin
   - Logs state change to serial

## 📡 Serial Output Example

```
Connecting to WiFi: YOUR_SSID
............
Connected! IP: 192.168.1.100
Starting Firebase Stream from root...
Stream started successfully!
[STREAM] /led/state = 1
[LED] → ON
[STREAM] /fan/state = 0
[FAN] → OFF
```

## 🔒 Security Best Practices

- **Change default credentials** before pushing to GitHub
- **Use strong WiFi passwords**
- **Implement Firebase security rules** for production
- **Enable SSL/TLS** for secure communication
- **Use environment variables** for sensitive data (PlatformIO)

### PlatformIO Environment Variables

Create `.env` file:
```
WIFI_SSID=YOUR_SSID
WIFI_PASSWORD=YOUR_PASSWORD
FB_API_KEY=YOUR_KEY
FB_DB_URL=YOUR_URL
```

### Firebase Security Rules (Recommended)

```json
{
  "rules": {
    "led": {
      ".write": "auth != null",
      ".read": "auth != null"
    },
    "fan": {
      ".write": "auth != null",
      ".read": "auth != null"
    },
    "socket": {
      ".write": "auth != null",
      ".read": "auth != null"
    }
  }
}
```

## 🧪 Testing

1. Start serial monitor to verify connection
2. Use the Dashboard to toggle devices
3. Watch relay actuation
4. Check for state changes in Firebase console
5. Verify serial output shows state changes

## 🐛 Troubleshooting

### WiFi Connection Issues
- **Problem**: Won't connect to WiFi
- **Solution**: Verify SSID/password, check WiFi band (2.4GHz), restart ESP32

### Firebase Connection Fails
- **Problem**: "Firebase not ready" messages
- **Solution**: Check API key, database URL, and credentials in code

### Relay Not Activating
- **Problem**: GPIO pins not controlling relays
- **Solution**: Verify pin connections, test with simple blink sketch, check relay polarity

### Serial Monitor Shows Garbage
- **Problem**: Unreadable output
- **Solution**: Set baud rate to 115200 in Serial Monitor

## 📚 Libraries Used

- **Firebase Arduino Client Library**: For Firebase integration
- **WiFi.h**: Built-in ESP32 WiFi library
- **Arduino.h**: Core Arduino framework

### Library Installation

1. Arduino IDE: Sketch > Include Library > Manage Libraries
2. Search "Firebase Arduino Client"
3. Install by Firebase

Or with PlatformIO:
```ini
lib_deps = 
    mobizt/Firebase Arduino Client Library for ESP8266 and ESP32
```

## 📖 Code Structure

```cpp
// Configuration constants
#define WIFI_SSID "..."
#define FB_API_KEY "..."

// Global objects
FirebaseData fbdo;
FirebaseAuth auth;
FirebaseConfig config;

// Function: WiFi connection
void connectWiFi()

// Function: Firebase initialization
void firebaseInit()

// Function: Device control
void updateDevice(int pin, String& name, bool isOn)

// Callbacks
void streamCallback(FirebaseStream data)     // Data received
void streamTimeoutCallback(bool timeout)     // Connection timeout

// Arduino core
void setup()      // Initialization
void loop()       // Main loop
```

## 🔧 Advanced Configuration

### Change Data Rate
```cpp
Firebase.RTDB.setBSSL(&fbdo, true);  // Enable SSL
Firebase.RTDB.setReadTimeout(&fbdo, 1000);  // 1 second timeout
```

### Multiple Devices
Add more pins and stream paths:
```cpp
#define AC_PIN 19
// In streamCallback:
else if (path == "/ac/state") {
  updateDevice(AC_PIN, "AC", isOn);
}
```

## 📝 License

MIT License - Feel free to use and modify

## 🤝 Contributing

Contributions welcome! Please submit pull requests.

---

**Happy IoT Development! 🚀**
