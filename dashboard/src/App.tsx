import { useState, useEffect } from 'react';
import { Lightbulb, Wind, Plug, Palette, Minimize2, Circle, Volume2, LogOut } from 'lucide-react';
import { ref, set, onValue } from 'firebase/database';
import { db } from './firebase';
import { LoginPage } from './components/LoginPage';
import { getStoredUser, logoutUser } from './auth';
import type { AuthUser } from './auth';

import type { DeviceCardProps, ThemeButtonProps, Themes, Devices } from './types';

const themes: Themes = {
  minimal: {
    name: 'Minimal Light',
    bg: 'bg-gray-50',
    cardBg: 'bg-white border border-gray-200',
    cardBgActive: 'bg-gray-900 border border-gray-900',
    text: 'text-gray-900',
    textMuted: 'text-gray-500',
    shadow: 'shadow-sm',
    iconBg: 'bg-gray-100',
    iconBgActive: 'bg-white',
  },
  monochrome: {
    name: 'Monochrome',
    bg: 'bg-black',
    cardBg: 'bg-neutral-900 border border-neutral-800',
    cardBgActive: 'bg-white border border-white',
    text: 'text-white',
    textMuted: 'text-neutral-400',
    shadow: 'shadow-none',
    iconBg: 'bg-neutral-800',
    iconBgActive: 'bg-neutral-900',
  },
  material: {
    name: 'Material Design',
    bg: 'bg-gradient-to-br from-blue-50 to-indigo-100',
    cardBg: 'bg-white border-0',
    cardBgActive: 'bg-gradient-to-br from-blue-600 to-indigo-600 border-0',
    text: 'text-gray-900',
    textMuted: 'text-gray-600',
    shadow: 'shadow-lg',
    iconBg: 'bg-blue-50',
    iconBgActive: 'bg-white/30',
  },
};

const DeviceCard = ({ icon: Icon, label, theme, isOn, onToggle }: DeviceCardProps) => {
  const t = themes[theme];
  
  return (
    <div
      onClick={onToggle}
      className={`
        group relative overflow-hidden rounded-xl p-4 cursor-pointer
        transition-all duration-300
        ${isOn ? t.cardBgActive : t.cardBg}
        ${t.shadow}
      `}
    >
      <div className="relative z-10">
        <div className={`
          inline-flex p-3 rounded-xl mb-3 transition-all duration-300
          ${isOn ? t.iconBgActive : t.iconBg}
          ${isOn ? 'scale-110' : ''}
        `}>
          <Icon className={`
            w-6 h-6 transition-all duration-300
            ${isOn && theme === 'monochrome' ? 'text-white' : ''}
            ${isOn && theme === 'minimal' ? 'text-gray-900' : ''}
            ${isOn && theme !== 'monochrome' && theme !== 'minimal' ? 'text-white' : ''}
            ${!isOn && theme === 'minimal' ? 'text-gray-700' : ''}
            ${!isOn && (theme === 'monochrome' || theme === 'dark' || theme === 'nord') ? 'text-white/70' : ''}
            ${!isOn && theme === 'glass' ? 'text-white/80' : ''}
            ${!isOn && theme === 'material' ? 'text-blue-600' : ''}
            ${isOn ? 'drop-shadow-lg' : ''}
          `} />
        </div>
        
        <h3 className={`
          text-lg font-semibold mb-2 transition-colors duration-300
          ${isOn && theme === 'monochrome' ? 'text-black' : ''}
          ${isOn && theme !== 'monochrome' ? 'text-white' : ''}
          ${!isOn ? t.text : ''}
        `}>
          {label}
        </h3>
        
        <div className={`
          inline-flex items-center gap-2 px-3 py-1.5 rounded-full text-sm font-medium
          transition-all duration-300
          ${isOn && theme === 'monochrome' ? 'bg-black/10 text-black' : ''}
          ${isOn && theme !== 'monochrome' ? 'bg-white/20 text-white' : ''}
          ${!isOn && theme === 'minimal' ? 'bg-gray-100 text-gray-700' : ''}
          ${!isOn && (theme === 'monochrome' || theme === 'dark' || theme === 'nord') ? 'bg-white/10 text-white/70' : ''}
          ${!isOn && theme === 'glass' ? 'bg-white/10 text-white/70' : ''}
          ${!isOn && theme === 'material' ? 'bg-blue-50 text-blue-700' : ''}
        `}>
          <div className={`
            w-2 h-2 rounded-full
            ${isOn ? 'bg-green-400 animate-pulse' : 'bg-gray-400'}
          `} />
          {isOn ? 'Active' : 'Inactive'}
        </div>
      </div>
      
      {isOn && (
        <div className="absolute inset-0 bg-gradient-to-br from-white/10 to-transparent opacity-50" />
      )}
    </div>
  );
};

const ThemeButton = ({ theme, currentTheme, onClick, icon: Icon }: ThemeButtonProps) => {
  const isActive = currentTheme === theme;
  const t = themes[theme];
  
  return (
    <button
      onClick={() => onClick(theme)}
      className={`
        relative group flex items-center gap-2 px-4 py-2.5 rounded-xl
        transition-all duration-300 font-medium text-sm
        ${isActive ? 'scale-110 ring-2' : 'hover:shadow-md'}
        ${
          isActive
            ? theme === 'monochrome'
              ? 'bg-white border border-black ring-black text-black'
              : theme === 'minimal'
                ? 'bg-gray-900 border border-gray-900 ring-gray-900 text-white'
                : 'bg-gradient-to-r from-blue-600 to-indigo-600 border border-blue-600 ring-blue-600 text-white'
            : t.cardBg + ' ' + t.text
        }
        ${!isActive ? t.shadow : 'shadow-lg'}
      `}
    >
      {Icon && (
        <Icon className={`w-5 h-5 transition-colors ${
          isActive && theme === 'monochrome'
            ? 'text-black'
            : isActive && theme === 'minimal'
              ? 'text-white'
              : isActive
                ? 'text-white'
                : theme === 'monochrome'
                  ? 'text-white'
                  : theme === 'minimal'
                    ? 'text-gray-900'
                    : 'text-gray-900'
        }`} />
      )}
      <span>{t.name}</span>
      {isActive && (
        <div className="absolute -inset-1 rounded-xl opacity-20 blur" 
          style={{
            background: theme === 'monochrome' ? '#000000' : theme === 'minimal' ? '#111827' : 'linear-gradient(to right, #2563eb, #4f46e5)'
          }} />
      )}
    </button>
  );
};

export default function App() {
  const [user, setUser] = useState<AuthUser | null>(() => getStoredUser());
  const [theme, setTheme] = useState(() => {
    const savedTheme = localStorage.getItem('smartHomeTheme');
    return savedTheme || 'minimal';
  });
  const [devices, setDevices] = useState({
    led: false,
    fan: false,
    socket: false,
    speaker: false,
  });

  const t = themes[theme];

  const handleLogout = () => {
    logoutUser();
    setUser(null);
  };

  const handleLogin = (loggedInUser: AuthUser) => {
    setUser(loggedInUser);
  };

  // If user is not authenticated, show login page
  if (!user) {
    return <LoginPage onLogin={handleLogin} />;
  }

  // Save theme to localStorage whenever it changes
  useEffect(() => {
    localStorage.setItem('smartHomeTheme', theme);
  }, [theme]);

  // Firebase listeners for each device
  useEffect(() => {
    const ledRef = ref(db, '/led/state');
    const fanRef = ref(db, '/fan/state');
    const socketRef = ref(db, '/socket/state');
    const speakerRef = ref(db, '/speaker/state');

    const unsubscribeLed = onValue(ledRef, (snapshot) => {
      setDevices(prev => ({ ...prev, led: snapshot.val() === "0" }));
    });

    const unsubscribeFan = onValue(fanRef, (snapshot) => {
      setDevices(prev => ({ ...prev, fan: snapshot.val() === "0" }));
    });

    const unsubscribeSocket = onValue(socketRef, (snapshot) => {
      setDevices(prev => ({ ...prev, socket: snapshot.val() === "0" }));
    });

    const unsubscribeSpeaker = onValue(speakerRef, (snapshot) => {
      setDevices(prev => ({ ...prev, speaker: snapshot.val() === "0" }));
    });

    return () => {
      unsubscribeLed();
      unsubscribeFan();
      unsubscribeSocket();
      unsubscribeSpeaker();
    };
  }, []);

  const toggleDevice = (deviceName: keyof Devices) => {
    const deviceRef = ref(db, `/${deviceName}/state`);
    const newState = devices[deviceName] ? "1" : "0";
    set(deviceRef, newState);
  };

  return (
    <div className={`min-h-screen ${t.bg} transition-all duration-700 p-4 md:p-8`}>
      <div className="max-w-6xl mx-auto">
        {/* Top Navigation Bar */}
        <div className="flex items-center justify-between mb-8 pb-4 border-b" style={{
          borderColor: theme === 'minimal' ? '#e5e7eb' : theme === 'monochrome' ? '#333333' : '#e0e7ff'
        }}>
          <div className={`text-sm font-medium ${t.text}`}>
            👤 <span className="font-semibold">{user.name}</span>
          </div>
          <button
            onClick={handleLogout}
            className={`flex items-center gap-2 px-4 py-2 rounded-lg transition-all duration-300 ${
              theme === 'minimal'
                ? 'bg-gray-200 hover:bg-gray-300 text-gray-900'
                : theme === 'monochrome'
                  ? 'bg-gray-800 hover:bg-gray-700 text-white'
                  : 'bg-blue-100 hover:bg-blue-200 text-blue-900'
            }`}
          >
            <LogOut className="w-4 h-4" />
            <span className="text-sm font-medium">Logout</span>
          </button>
        </div>

        {/* Header */}
        <div className="text-center mb-12">
          <div className="inline-block mb-4 px-4 py-2 rounded-full backdrop-blur-sm" style={{
            background: theme === 'minimal' ? 'rgba(0,0,0,0.05)' : theme === 'monochrome' ? 'rgba(255,255,255,0.1)' : 'rgba(59, 130, 246, 0.1)'
          }}>
            <p className={`text-sm font-medium tracking-wider ${t.textMuted}`}>
              {t.name.toUpperCase()}
            </p>
          </div>
          <h1 className={`text-5xl md:text-6xl font-bold mb-4 tracking-tight transition-all duration-500 ${t.text}`}>
            Smart Home
          </h1>
          <p className={`text-lg md:text-xl transition-all duration-500 ${t.textMuted}`}>
            Control your connected devices with style
          </p>
        </div>

        {/* Device Grid */}
        <div className="grid grid-cols-2 md:grid-cols-4 gap-4 max-w-4xl mx-auto mb-16">
          <DeviceCard
            icon={Lightbulb}
            name="led"
            label="Light"
            theme={theme}
            isOn={devices.led}
            onToggle={() => toggleDevice('led')}
          />
          <DeviceCard
            icon={Wind}
            name="fan"
            label="Fan"
            theme={theme}
            isOn={devices.fan}
            onToggle={() => toggleDevice('fan')}
          />
          <DeviceCard
            icon={Plug}
            name="socket"
            label="Socket"
            theme={theme}
            isOn={devices.socket}
            onToggle={() => toggleDevice('socket')}
          />
          <DeviceCard
            icon={Volume2}
            name="speaker"
            label="Speaker"
            theme={theme}
            isOn={devices.speaker}
            onToggle={() => toggleDevice('speaker')}
          />
        </div>

        {/* Theme Selector */}
        <div className="space-y-8">
          <div className="text-center">
            <h2 className={`text-3xl font-bold mb-2 transition-all duration-500 ${t.text}`}>
              Choose Your Style
            </h2>
            <p className={`text-sm transition-all duration-500 ${t.textMuted}`}>
              Switch between themes to customize your experience
            </p>
          </div>
          
          <div className="flex flex-wrap justify-center gap-4 px-4 py-6 rounded-2xl" style={{
            background: theme === 'minimal' ? 'rgba(0,0,0,0.03)' : theme === 'monochrome' ? 'rgba(255,255,255,0.05)' : 'rgba(59, 130, 246, 0.05)'
          }}>
            <ThemeButton theme="minimal" currentTheme={theme} onClick={setTheme} icon={Minimize2} />
            <ThemeButton theme="monochrome" currentTheme={theme} onClick={setTheme} icon={Circle} />
            <ThemeButton theme="material" currentTheme={theme} onClick={setTheme} icon={Palette} />
          </div>
        </div>

        {/* Footer */}
        <footer className={`text-center mt-16 transition-all duration-500 ${t.textMuted} text-sm`}>
          <div className="flex items-center justify-center gap-2">
            <div className="w-2 h-2 rounded-full bg-green-400 animate-pulse" />
            <span>All devices connected and synced</span>
          </div>
        </footer>
      </div>
    </div>
  );
}