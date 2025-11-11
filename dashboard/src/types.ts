import type { LucideIcon } from 'lucide-react';

export interface Theme {
  name: string;
  bg: string;
  cardBg: string;
  cardBgActive: string;
  text: string;
  textMuted: string;
  shadow: string;
  iconBg: string;
  iconBgActive: string;
}

export interface Themes {
  [key: string]: Theme;
}

export interface DeviceCardProps {
  icon: LucideIcon;
  name: string;
  label: string;
  theme: string;
  isOn: boolean;
  onToggle: () => void;
}

export interface ThemeButtonProps {
  theme: string;
  currentTheme: string;
  onClick: (theme: string) => void;
  icon: LucideIcon;
}

export interface Devices {
  led: boolean;
  fan: boolean;
  socket: boolean;
  speaker: boolean;
}