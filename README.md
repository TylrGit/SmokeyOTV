## Global AI Disclosure:
 - Zed's AI line completion was used in the making of this project.
 - Google's Gemini frequently assisted with code examples, explanations, and debugging.
 - Helped me understand constexpr and inline keywords for in-header static initialization.
 - Informed that prewriting outputs before pin initialize could eliminate possible issues

# 1. Build (test)
arduino-cli compile --libraries libraries

# 2. Build and flash
arduino-cli compile --libraries libraries -u -p COM12

# 3. Clean (hard reset)
arduino-cli cache clean && rmdir /s /q build

# 4. Serial monitor
arduino-cli monitor -p COM12 -c baudrate=9600

# Reconfigure libraries
arduino-cli compile --libraries ./libraries --fqbn arduino:renesas_uno:unor4wifi --only-compilation-database --build-path build .

# Flag: --build-path build



## Arduino Resources & Libraries

- [Quick Reference](https://cdn.sparkfun.com/assets/2/5/4/1/8/NewArduinoCheatsheet_1.pdf)
- [Omron Flame Sensor](https://github.com/omron-devhub/d6t-2jcieev01-arduino)

# Electronic Pin Stuff

- Limit switches: GND and IN only (GND = C, IN NUMBER = NC)
- SDA/SCL for flame sensor needs pull up resistor (4.7kΩ)
- H-bridge for Left 2 and Right 2.
