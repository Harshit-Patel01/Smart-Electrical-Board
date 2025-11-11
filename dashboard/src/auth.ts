// Hardcoded user credentials (limited users only)
export const AUTHORIZED_USERS = [
  {
    id: '1',
    name: 'Admin User',
    email: '',  // Set a valid email here
    password: ''  // Set a secure password here
  }
];

export interface AuthUser {
  id: string;
  name: string;
  email: string;
}

export const authenticateUser = (
  email: string,
  password: string
): AuthUser | null => {
  const user = AUTHORIZED_USERS.find(
    (u) => u.email === email && u.password === password
  );

  if (user) {
    return {
      id: user.id,
      name: user.name,
      email: user.email,
    };
  }

  return null;
};

export const getStoredUser = (): AuthUser | null => {
  const stored = localStorage.getItem('smartHomeUser');
  if (stored) {
    try {
      return JSON.parse(stored);
    } catch {
      return null;
    }
  }
  return null;
};

export const saveUser = (user: AuthUser): void => {
  localStorage.setItem('smartHomeUser', JSON.stringify(user));
};

export const logoutUser = (): void => {
  localStorage.removeItem('smartHomeUser');
};
