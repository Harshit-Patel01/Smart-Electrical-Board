# Contributing to Switch Board

We welcome contributions to the Switch Board project! This document provides guidelines and instructions for contributing.

## 🚀 Getting Started

1. Fork the repository
2. Clone your fork locally
3. Create a new branch for your feature: `git checkout -b feature/your-feature-name`
4. Make your changes
5. Commit with clear messages: `git commit -m 'Add new feature'`
6. Push to your branch: `git push origin feature/your-feature-name`
7. Open a Pull Request

## 📋 Code Standards

### JavaScript/TypeScript
- Use TypeScript for type safety
- Follow ESLint rules: `npm run lint`
- Use meaningful variable names
- Add comments for complex logic
- Format code consistently

### C++ (ESP32)
- Follow Arduino conventions
- Use clear variable names
- Add comments in code
- Test on hardware before committing

## 🔍 Before Submitting

1. **Remove Sensitive Data**
   - No API keys or credentials
   - No personal information
   - Check `.gitignore` is configured

2. **Test Your Changes**
   - Dashboard: `npm run dev` and test manually
   - ESP32: Upload to device and verify functionality

3. **Update Documentation**
   - Update README.md if needed
   - Add comments to complex code
   - Update CHANGELOG.md (if exists)

4. **Lint and Format**
   - Run `npm run lint` in dashboard
   - Check code formatting

## 🐛 Reporting Issues

When reporting issues, please include:
- Detailed description of the problem
- Steps to reproduce
- Expected vs actual behavior
- Your environment (OS, Node version, etc.)
- Screenshots/logs if applicable

## 💡 Feature Requests

- Clearly describe the feature
- Explain the use case
- Provide examples if possible
- Consider performance implications

## 📝 Pull Request Process

1. Update README if needed
2. Add tests if applicable
3. Ensure code passes linting
4. Provide clear PR description
5. Link related issues
6. Be responsive to review feedback

## 🏗️ Project Structure

```
Switch-Board/
├── dashboard/         # React web app
├── esp32/             # ESP32 firmware
└── README.md          # Main documentation
```

## 📚 Development Tips

### Dashboard Development
```bash
cd dashboard
npm install
npm run dev          # Start dev server
npm run build        # Build for production
npm run lint         # Check code
```

### ESP32 Development
- Use PlatformIO for easier setup
- Monitor serial output: `pio device monitor`
- Upload with: `pio run -t upload`

## 🔒 Security

- Never commit credentials
- Use `.env` files for sensitive data
- Follow Firebase security best practices
- Test authorization carefully

## 📜 License

By contributing, you agree your code will be under the same license as the project (MIT).

## ❓ Questions?

- Open an issue with the `question` label
- Check existing issues for answers
- Review documentation thoroughly

---

Thank you for contributing to Switch Board! 🙏
