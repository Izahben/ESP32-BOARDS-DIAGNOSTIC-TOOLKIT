# ESP32-BOARDS-DIAGNOSTIC-TOOLKIT
Hardware diagnostic toolkit for ESP32-BOARDS: tests CPU, PSRAM, GPIO, ADC, I2C, and WiFi functionality.
📌 ESP32-S3 Diagnostic Toolkit

A lightweight hardware diagnostic tool for testing core subsystems of an ESP32-S3 board using the Arduino framework.

🚀 Features

This project verifies the following:

✅ CPU & chip information
✅ Flash size detection
✅ PSRAM detection and allocation test
✅ GPIO output test
✅ ADC reading
✅ I2C bus scan
✅ WiFi network scan

🧠 Why this exists

When working with ESP32 boards (especially new or custom boards), it’s critical to confirm that:

The board is not defective
PSRAM is properly configured
GPIO and peripherals are functional

This tool provides a quick, reliable way to validate hardware before building complex projects.

📟 Expected Output

Example serial output:
Chip model: ESP32-S3
Flash size: 16 MB
PSRAM detected: YES
PSRAM allocation OK
GPIO test DONE
ADC reading: 3000+
I2C scan complete, devices found: 0
Networks found: X

⚠️ Notes
ADC readings may vary if the pin is floating
I2C scan will show 0 devices if none are connected
Ensure PSRAM is enabled in Arduino IDE
