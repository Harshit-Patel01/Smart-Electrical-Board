# Smart Home Dashboard

A modern React-based web dashboard for controlling smart home devices in real-time using Firebase Realtime Database.

## 🎨 Features

- **Real-time Control**: Toggle devices on/off instantly with Firebase Realtime Database
- **Modern UI**: Beautiful, responsive design with Tailwind CSS
- **Dark Mode**: Automatic dark mode support
- **Mobile Responsive**: Works seamlessly on desktop, tablet, and mobile
- **Live Updates**: See state changes from other clients in real-time
- **Beautiful Icons**: Uses react-icons for visual feedback
- **Type-Safe**: Built with TypeScript for reliability

## 🚀 Quick Start

### Prerequisites
- Node.js 16+ 
- npm or yarn

### Installation

```bash
# Install dependencies
npm install

# Configure Firebase (see Configuration section below)

# Start development server
npm run dev

# Build for production
npm run build

# Preview production build
npm run preview
```

## 🔧 Configuration

### Firebase Setup

1. **Create a Firebase Project**
   - Go to [Firebase Console](https://console.firebase.google.com)
   - Create a new project
   - Enable Realtime Database

2. **Get Firebase Credentials**
   - Go to Project Settings
   - Copy Web app configuration

3. **Update `src/firebase.ts`**
   ```typescript
   const firebaseConfig = {
     apiKey: "YOUR_API_KEY",
     databaseURL: "YOUR_DATABASE_URL",
     projectId: "YOUR_PROJECT_ID",
     storageBucket: "YOUR_STORAGE_BUCKET",
     messagingSenderId: "YOUR_MESSAGING_SENDER_ID",
     appId: "YOUR_APP_ID"
   };
   ```

### Firebase Database Structure

Create the following structure in your Realtime Database:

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

## 📁 Project Structure

```
src/
├── components/
│   └── DeviceCard.tsx    # Reusable device control component
├── App.tsx               # Main application component
├── App.css               # Global styles
├── index.css             # Tailwind CSS imports
├── main.tsx              # Application entry point
├── firebase.ts           # Firebase configuration
└── vite-env.d.ts         # Vite type definitions
```

## 🎮 Component Overview

### DeviceCard Component

The main component for displaying and controlling devices.

**Props:**
- `name`: Device identifier ('led' | 'fan' | 'socket')
- `label`: Display name for the device

**Features:**
- Real-time state synchronization
- Click to toggle on/off
- Visual feedback with color changes
- Icon animation when active
- Automatic state updates from Firebase

## 📦 Dependencies

- **React 19.1.1** - UI library
- **TypeScript 5.9.3** - Type safety
- **Vite 7.1.7** - Build tool
- **Tailwind CSS 3.3.5** - Utility-first CSS framework
- **Firebase 12.5.0** - Backend and database
- **react-icons 5.5.0** - Icon library

## 🎯 Available Scripts

```bash
npm run dev        # Development server
npm run build      # Build for production
npm run lint       # Lint code
npm run preview    # Preview production build
```

## 🎨 Styling

Uses Tailwind CSS for styling. Customize in `tailwind.config.js`.

## 🚀 Deployment

Build and deploy to any static hosting:

```bash
npm run build
# Deploy the dist/ folder
``
