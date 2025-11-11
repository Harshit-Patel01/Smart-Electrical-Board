# Quick Reference

## 🚀 Quick Start Commands

### Dashboard
```bash
cd dashboard
npm install          # Install dependencies
npm run dev          # Start dev server (http://localhost:5173)
npm run build        # Build for production
npm run lint         # Check code quality
npm run preview      # Preview production build
```

### ESP32
```bash
cd esp32
pio run -t upload    # Build and upload firmware
pio device monitor   # Monitor serial output (115200 baud)
pio run              # Just build
```

---

## 🔧 Important File Locations

### Configuration Files
- **Dashboard Firebase**: `dashboard/src/firebase.ts`
- **Dashboard Env**: `dashboard/.env.local` (local only)
- **ESP32 Credentials**: `esp32/src/main.cpp` (lines ~10-15)
- **ESP32 Pins**: `esp32/src/main.cpp` (lines ~18-20)

### Documentation
- **Main Guide**: `README.md`
- **Setup Guide**: `SETUP.md`
- **Security Guide**: `SECURITY.md`
- **Contributing**: `CONTRIBUTING.md`
- **Dashboard Docs**: `dashboard/README.md`
- **ESP32 Docs**: `esp32/README.md`

---

## 📊 Firebase Database Structure

```json
{
  "led": { "state": "0" or "1" },
  "fan": { "state": "0" or "1" },
  "socket": { "state": "0" or "1" }
}
```

---

## 🔑 Required Environment Variables

### Dashboard (.env.local)
```
VITE_FIREBASE_API_KEY=xxx
VITE_FIREBASE_DATABASE_URL=xxx
VITE_FIREBASE_PROJECT_ID=xxx
VITE_FIREBASE_STORAGE_BUCKET=xxx
VITE_FIREBASE_MESSAGING_SENDER_ID=xxx
VITE_FIREBASE_APP_ID=xxx
```

### ESP32 (in main.cpp)
```cpp
#define WIFI_SSID "YOUR_SSID"
#define WIFI_PASSWORD "YOUR_PASSWORD"
#define FB_API_KEY "YOUR_API_KEY"
#define FB_DB_URL "YOUR_DB_URL"
#define USER_EMAIL "YOUR_EMAIL"
#define USER_PASSWORD "YOUR_PASSWORD"
```

---

## 🎮 Device Control

| Device | Pin | State 0 | State 1 |
|--------|-----|---------|---------|
| LED    | 4   | Off     | On      |
| Fan    | 5   | Off     | On      |
| Socket | 18  | Off     | On      |

---

## 🔍 Troubleshooting Checklist

### Dashboard Won't Start
- [ ] Node.js v16+ installed: `node -v`
- [ ] Dependencies installed: `npm install`
- [ ] Firebase configured in .env.local
- [ ] Port 5173 not in use

### Dashboard Won't Connect to Firebase
- [ ] Firebase URL correct
- [ ] All env variables set
- [ ] Firebase database enabled
- [ ] Internet connection active

### ESP32 Won't Upload
- [ ] USB cable working
- [ ] Correct board selected
- [ ] Correct COM port selected
- [ ] Driver installed (CP210x/CH340)

### ESP32 Won't Connect to WiFi
- [ ] SSID correct (case-sensitive)
- [ ] Password correct
- [ ] WiFi is 2.4GHz (not 5GHz)
- [ ] Router in range

### ESP32 Won't Connect to Firebase
- [ ] API key correct
- [ ] Database URL correct
- [ ] Email/password correct
- [ ] Internet connection active
- [ ] Firebase project enabled

---

## 📱 Testing Workflow

1. Start dashboard: `npm run dev`
2. Open http://localhost:5173
3. Check Firebase console
4. Upload ESP32 firmware
5. Check serial monitor
6. Click device cards - should toggle
7. Check Firebase - state should change
8. Check ESP32 serial - should log change
9. Check relay activation (if hardware connected)

---

## 🐛 Debug Tips

### Dashboard
- Open DevTools: F12
- Check Console tab for errors
- Check Network tab for Firebase calls
- Use localStorage for debugging state

### ESP32
- Serial Monitor: 115200 baud
- Watch for connection messages
- Look for [STREAM] log entries
- Check [ERROR] messages

---

## 📦 Dependency Versions

### Dashboard
- React: 19.1.1
- TypeScript: 5.9.3
- Tailwind: 3.3.5
- Firebase: 12.5.0
- Vite: 7.1.7

### ESP32
- Firebase Arduino Client
- Adafruit GFX
- Adafruit SSD1306

---

## 🔒 Security Reminders

✅ DO:
- Use .env.local for secrets
- Change default credentials
- Use strong passwords
- Keep dependencies updated
- Review security rules

❌ DON'T:
- Commit .env files
- Hardcode API keys
- Use default passwords
- Skip security rules
- Ignore vulnerabilities

---

## 🔗 Useful Links

- [Firebase Console](https://console.firebase.google.com)
- [React Docs](https://react.dev)
- [ESP32 Docs](https://docs.espressif.com)
- [Tailwind Docs](https://tailwindcss.com)
- [Vite Docs](https://vitejs.dev)

---

## 💬 Getting Help

1. Check relevant README files
2. Review documentation
3. Check SETUP.md troubleshooting
4. Review SECURITY.md
5. Open GitHub issue with details

---

## ✅ Pre-Launch Checklist

- [ ] Firebase credentials configured
- [ ] WiFi credentials set
- [ ] GPIO pins verified
- [ ] Dashboard builds: `npm run build`
- [ ] ESP32 uploads successfully
- [ ] Serial monitor shows connection
- [ ] Device cards toggle state
- [ ] Firebase database updates
- [ ] Relays activate correctly
- [ ] No sensitive data in repo

---

**Happy Coding! 🚀**
