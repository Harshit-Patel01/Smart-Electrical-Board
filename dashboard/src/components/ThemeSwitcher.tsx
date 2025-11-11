import { Moon, Sun, Palette, Layers, Contrast, Box } from 'lucide-react';
import { useEffect } from 'react';

const themes = [
  { id: 'dark',      label: 'Dark',      icon: Moon },
  { id: 'light',     label: 'Light',     icon: Sun },
  { id: 'purple',    label: 'Purple',    icon: Palette },
  { id: 'minimal',   label: 'Minimal',   icon: Layers },
  { id: 'monochrome',label: 'Mono',      icon: Contrast },
  { id: 'material',  label: 'Material',  icon: Box },
] as const;

export const ThemeSwitcher = () => {
  const setTheme = (t: string) => {
    document.documentElement.setAttribute('data-theme', t);
    localStorage.setItem('theme', t);
  };

  useEffect(() => {
    const saved = localStorage.getItem('theme') ?? 'dark';
    setTheme(saved);
  }, []);

  return (
    <div className="flex flex-wrap gap-2 justify-center">
      {themes.map(({ id, label, icon: Icon }) => (
        <button
          key={id}
          onClick={() => setTheme(id)}
          className={`
            flex items-center gap-1.5 px-3 py-1.5 rounded-full text-xs font-medium
            transition-all duration-300
            bg-[var(--card-bg)] border border-[var(--card-border)]
            hover:shadow-md hover:scale-105
            data-[active]:ring-2 data-[active]:ring-[var(--accent)]
          `}
          data-active={document.documentElement.getAttribute('data-theme') === id}
        >
          <Icon className="w-4 h-4" />
          {label}
        </button>
      ))}
    </div>
  );
};