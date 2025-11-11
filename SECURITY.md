# Security Guidelines

## 🔒 Important Security Considerations

This document outlines important security practices when using and deploying the Switch Board project.

## ⚠️ Credentials and Secrets

### Never Commit Secrets
- **DO NOT** commit Firebase credentials to the repository
- **DO NOT** commit WiFi passwords
- **DO NOT** commit API keys or tokens
- Always use `.env` files for sensitive data

### Environment Variables
Use environment variables instead of hardcoding credentials:

**Dashboard (.env.local)**
```
VITE_FIREBASE_API_KEY=xxx
VITE_FIREBASE_DATABASE_URL=xxx
```

**ESP32 (Use platformio.ini or board config)**
```ini
build_flags = 
  -D WIFI_SSID="YOUR_SSID"
  -D WIFI_PASSWORD="YOUR_PASSWORD"
```

## 🔐 Firebase Security

### Database Security Rules
Implement proper security rules in Firebase:

```json
{
  "rules": {
    "led": {
      ".write": "auth != null && auth.uid == 'AUTHORIZED_USER_UID'",
      ".read": "auth != null && auth.uid == 'AUTHORIZED_USER_UID'"
    },
    "fan": {
      ".write": "auth != null && auth.uid == 'AUTHORIZED_USER_UID'",
      ".read": "auth != null && auth.uid == 'AUTHORIZED_USER_UID'"
    },
    "socket": {
      ".write": "auth != null && auth.uid == 'AUTHORIZED_USER_UID'",
      ".read": "auth != null && auth.uid == 'AUTHORIZED_USER_UID'"
    }
  }
}
```

### Authentication
- Use strong, unique passwords
- Enable two-factor authentication on Firebase account
- Use service accounts for server-to-server communication
- Rotate credentials regularly

### API Key Restrictions
In Firebase Console:
1. Go to Project Settings > API keys
2. Restrict keys to Realtime Database
3. Set IP restrictions for production

## 🌐 Network Security

### WiFi Security
- Use WPA2/WPA3 encryption
- Use strong WiFi passwords (16+ characters)
- Hide SSID for additional security (optional)
- Use separate IoT network if available

### HTTPS/SSL
- Always use HTTPS for web dashboard in production
- Enable SSL certificate verification
- Use Firebase's built-in SSL support

## 📱 Device Security

### ESP32 Firmware
- Update firmware regularly
- Use secure boot if available
- Don't expose serial debug ports in production
- Use JTAG/debugger protection

### Relay Security
- Implement safe failure modes
- Use redundant safety mechanisms
- Regular maintenance and inspection
- Proper electrical safety standards

## 🔑 Authentication Best Practices

### Firebase Auth
```typescript
// Good: Validate user before allowing changes
const user = auth.currentUser;
if (user && user.emailVerified) {
  // Allow operation
}

// Bad: No validation
// Directly modify database without checking
```

### Rate Limiting
Implement rate limiting to prevent abuse:
```javascript
// Implement exponential backoff on repeated failures
const MAX_RETRIES = 3;
const RETRY_DELAY = 1000; // ms
```

## 📊 Data Privacy

### Sensitive Information
- Don't log credentials
- Don't store unnecessary personal data
- Comply with GDPR/privacy regulations
- Implement data retention policies

### Data Encryption
- Use encrypted connections (HTTPS/TLS)
- Consider database encryption
- Encrypt sensitive configuration files

## 🛡️ Dependency Security

### Regular Updates
```bash
# Check for vulnerabilities
npm audit

# Update dependencies
npm update

# Fix security issues
npm audit fix
```

### Trusted Sources
- Only use packages from official sources
- Check package maintainers
- Review package.json dependencies
- Use lock files (package-lock.json)

## 🚀 Deployment Security

### Production Checklist
- [ ] No hardcoded secrets
- [ ] Security rules configured in Firebase
- [ ] HTTPS enabled
- [ ] Strong authentication in place
- [ ] Regular backups
- [ ] Monitoring and logging
- [ ] Access control configured
- [ ] Rate limiting implemented

### Server Deployment
- Use environment variables for all secrets
- Restrict API key permissions
- Enable CORS appropriately
- Implement request validation
- Use security headers

## 🔍 Monitoring and Logging

### Firebase Monitoring
- Monitor Firebase usage
- Set up alerts for unusual activity
- Review access logs
- Check failed authentication attempts

### Application Logging
- Log important events
- Don't log sensitive data
- Implement log rotation
- Secure log storage

## 📋 Incident Response

### If Credentials Are Compromised
1. **Immediately** rotate all credentials
2. Revoke Firebase tokens
3. Change WiFi password
4. Update ESP32 firmware
5. Review security rules
6. Check Firebase for unauthorized changes

### Reporting Security Issues
- Do NOT post security vulnerabilities publicly
- Email security report to project maintainers
- Include detailed vulnerability description
- Allow reasonable time for patching

## 🔗 Additional Resources

- [Firebase Security Best Practices](https://firebase.google.com/docs/database/security)
- [OWASP Top 10](https://owasp.org/www-project-top-ten/)
- [ESP32 Security](https://docs.espressif.com/projects/esp-idf/en/latest/esp32/security/)
- [Node.js Security Best Practices](https://nodejs.org/en/docs/guides/security/)

## ✅ Security Checklist

Before deploying to production:

- [ ] All credentials in environment variables
- [ ] Firebase security rules implemented
- [ ] HTTPS enabled
- [ ] Strong passwords set
- [ ] API keys restricted
- [ ] Rate limiting configured
- [ ] Access logs reviewed
- [ ] Backup strategy in place
- [ ] Monitoring configured
- [ ] Team trained on security

---

**Security is everyone's responsibility. Thank you for keeping Switch Board secure!**
