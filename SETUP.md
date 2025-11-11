# Complete Setup Guide

This guide walks you through setting up the Switch Board project from scratch.

## 📋 Table of Contents

1. [Prerequisites](#prerequisites)
2. [Firebase Setup](#firebase-setup)
3. [Dashboard Setup](#dashboard-setup)
4. [ESP32 Setup](#esp32-setup)
5. [Testing](#testing)
6. [Troubleshooting](#troubleshooting)

## Prerequisites

### Software Required
- **Node.js** (v16 or higher) - [Download](https://nodejs.org/)
- **Git** - [Download](https://git-scm.com/)
- **Arduino IDE** or **PlatformIO** - [Download](https://www.arduino.cc/en/software)
- **Firebase Account** - [Create Free Account](https://firebase.google.com/)

### Hardware Required
- ESP32 Development Board
- 3x Relay Modules
- USB Cable for programming
- Power supply

---

## Firebase Setup

### Step 1: Create Firebase Project

1. Go to [Firebase Console](https://console.firebase.google.com)
2. Click "Add project"
3. Enter project name (e.g., "switch-board")
4. Accept terms and click "Create project"
5. Wait for project creation to complete

### Step 2: Enable Realtime Database

1. In Firebase console, go to "Build" → "Realtime Database"
2. Click "Create Database"
3. Select your region
4. Choose "Start in test mode" for development
5. Click "Enable"

### Step 3: Create Authentication User

1. Go to "Build" → "Authentication"
2. Click "Get Started"
3. Select "Email/Password" provider
4. Click "Enable"
5. Go to "Users" tab
6. Click "Add user"
7. Enter email and password (note these down)
8. Click "Add user"

### Step 4: Get Firebase Credentials

1. Go to Project Settings (gear icon)
2. Select "Project settings"
3. Scroll to "Your apps"
4. Click "Add app" → "Web"
5. Enter app name (e.g., "switch-dashboard")
6. Copy the config object
7. Save this for later

### Step 5: Get Database URL

1. Go to Realtime Database
2. Copy the URL (format: `https://project-name.firebasedatabase.app`)

---

## Dashboard Setup

### Step 1: Clone and Navigate

```bash
git clone https://github.com/YOUR_USERNAME/Switch-Board.git
cd Switch-Board/dashboard
```

### Step 2: Install Dependencies

```bash
npm install
```

### Step 3: Configure Firebase

1. Create `.env.local` file in dashboard folder:

```bash
VITE_FIREBASE_API_KEY=your_api_key_from_config
VITE_FIREBASE_DATABASE_URL=your_database_url
VITE_FIREBASE_PROJECT_ID=your_project_id
VITE_FIREBASE_STORAGE_BUCKET=your_storage_bucket
VITE_FIREBASE_MESSAGING_SENDER_ID=your_messaging_id
VITE_FIREBASE_APP_ID=your_app_id
```

2. Or update `src/firebase.ts` directly:

```typescript
const firebaseConfig = {
  apiKey: "YOUR_API_KEY",
  databaseURL: "https://your-project.firebasedatabase.app",
  projectId: "your-project-id",
  storageBucket: "your-project.appspot.com",
  messagingSenderId: "your-messaging-id",
  appId: "your-app-id"
};
```

### Step 4: Test Dashboard

```bash
npm run dev
```

Open http://localhost:5173 in your browser. You should see the Smart Home Control dashboard.

### Step 5: Create Database Structure

In Firebase console, go to Realtime Database and manually create this structure:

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

Or click the button to add child and create manually.

---

## ESP32 Setup

### Step 1: Install Arduino IDE or PlatformIO

**Option A: Arduino IDE**
1. Download from [Arduino.cc](https://www.arduino.cc/en/software)
2. Install ESP32 board package:
   - Go to Tools → Board Manager
   - Search "ESP32"
   - Install by Espressif Systems

**Option B: PlatformIO (Recommended)**
1. Install VSCode extension: "PlatformIO IDE"
2. Open PlatformIO home

### Step 2: Open ESP32 Code

1. Navigate to `esp32/` folder
2. Open `src/main.cpp`

### Step 3: Update Credentials

Replace these constants in `src/main.cpp`:

```cpp
#define WIFI_SSID       "YOUR_WIFI_SSID"
#define WIFI_PASSWORD   "YOUR_WIFI_PASSWORD"
#define FB_API_KEY      "YOUR_FIREBASE_API_KEY"
#define FB_DB_URL       "https://your-project.firebasedatabase.app/"
#define USER_EMAIL      "YOUR_USER_EMAIL"        // From Firebase auth
#define USER_PASSWORD   "YOUR_USER_PASSWORD"      // From Firebase auth
```

### Step 4: Configure Hardware Pins (Optional)

If using different GPIO pins, update:

```cpp
#define LED_PIN     4      // Change as needed
#define FAN_PIN     5      // Change as needed
#define SOCKET_PIN  18     // Change as needed
```

### Step 5: Upload to ESP32

**Using Arduino IDE:**
1. Select Tools → Board → ESP32 Dev Module
2. Select correct COM port
3. Click Upload button
4. Wait for upload to complete

**Using PlatformIO:**
```bash
cd esp32
pio run -t upload
```

### Step 6: Verify Connection

Open Serial Monitor (115200 baud):

```
Connecting to WiFi: YOUR_SSID
...
Connected! IP: 192.168.1.100
Starting Firebase Stream from root...
Stream started successfully!
```

---

## Testing

### Test Dashboard Controls

1. Open dashboard at http://localhost:5173
2. Click on "Light" card - should toggle between ON/OFF
3. Check Firebase console - state should change
4. Check ESP32 serial monitor - should show state change

### Test Real-time Updates

1. Open Firebase Realtime Database console
2. Manually change `/led/state` from "0" to "1"
3. Dashboard should update instantly
4. ESP32 should log the change

### Test Hardware Control

1. With ESP32 and relays connected:
2. Toggle devices in dashboard
3. Relays should activate/deactivate
4. Verify electrical connections

---

## Troubleshooting

### Dashboard Issues

#### Port already in use
```bash
npm run dev -- --port 5174
```

#### Firebase connection fails
- Verify all credentials in `.env.local`
- Check database URL format
- Ensure Realtime Database is enabled

#### Cards not updating
- Open browser console (F12)
- Check for error messages
- Verify Firebase database rules

### ESP32 Issues

#### Can't upload
- Verify USB cable is working
- Check COM port in device manager
- Reinstall USB drivers if needed
- Try different USB port

#### Won't connect to WiFi
- Verify SSID and password
- Check WiFi band (must be 2.4GHz)
- Restart router
- Check ESP32 power supply

#### Firebase connection fails
- Verify credentials are correct
- Check database URL
- Confirm Firebase auth user exists
- Look at serial monitor for specific error

#### GPIO pins not working
- Test with simple blink sketch
- Check relay module connections
- Verify pin numbers in code
- Test power supply voltage

### Firebase Issues

#### Can't create database
- Verify you're in correct Firebase project
- Check account quota limit
- Try different region

#### Security rules blocking
- Go to Realtime Database → Rules
- Ensure rules allow read/write:
```json
{
  "rules": {
    ".read": true,
    ".write": true
  }
}
```

---

## Next Steps

1. **Customize UI**: Edit colors and layout in dashboard
2. **Add More Devices**: Add more device cards in `App.tsx`
3. **Implement Authentication**: Secure dashboard with login
4. **Deploy**: Host dashboard on Firebase Hosting or Vercel
5. **Monitor**: Set up Firebase alerts and monitoring

---

## Useful Links

- [Firebase Documentation](https://firebase.google.com/docs)
- [React Documentation](https://react.dev)
- [ESP32 Docs](https://docs.espressif.com/projects/esp-idf/)
- [Tailwind CSS Docs](https://tailwindcss.com/docs)

---

## Support

If you encounter issues:
1. Check relevant troubleshooting section
2. Review error messages carefully
3. Check serial monitor for ESP32 errors
4. Open an issue on GitHub with:
   - What you were trying to do
   - Error messages
   - What you've already tried

Happy coding! 🎉
