# 🌿 Smart Plant Watering System Using ESP32 💧

![ESP32 Banner](https://img.shields.io/badge/Platform-ESP32-blue?style=for-the-badge)  
🚀 A Smart IoT-based irrigation system for automatic plant watering using real-time soil moisture monitoring.

---

## 📘 Overview

This project demonstrates a **Smart Plant Watering System** that leverages the **ESP32 microcontroller** to automate irrigation based on soil moisture readings. Designed for gardens, greenhouses, and smart agriculture setups, this system ensures optimal water usage and improves plant health with minimal human intervention. 🪴✨

---

## 🎯 Project Objectives

- ✅ Automate irrigation using real-time soil data.
- 🌐 Enable wireless monitoring and manual control via web/mobile.
- 🌱 Conserve water by watering only when needed.
- 📲 Support scalable smart gardening practices.

---

## 🧩 System Components

| Component | Function |
|----------|----------|
| 🔌 **ESP32** | Central controller with built-in Wi-Fi |
| 🌡️ **Soil Moisture Sensor** | Detects real-time soil humidity |
| 🚿 **Water Pump (5V/12V)** | Delivers water to the plant |
| ⚡ **Relay Module** | Controls pump ON/OFF |
| 💧 **Water Reservoir** | Holds irrigation water |
| 🧪 **Optional Sensors** | DHT11/DHT22 for temperature/humidity |
| 📺 **OLED Display** *(optional)* | Local visualization of data |
| 🔋 **Power Supply** | Provides current to ESP32 & pump |

---

## 🔧 Working Methodology

1. **Sensor Interface**  
   - Moisture sensor connected to ESP32 ADC pins.

2. **Data Processing**  
   - Reads and compares soil moisture with thresholds.

3. **Irrigation Logic**  
   - If soil is dry, the relay activates the pump until ideal moisture is restored.

4. **Wireless Control**  
   - ESP32 hosts a local web server for live monitoring and manual overrides.

---

## 🌐 Live Web Interface Preview

The ESP32 serves a minimal yet interactive webpage to control the system and view real-time data:

- Soil moisture 🌾
- Pump status 💡
- Mode (Auto/Manual) 🔁

> ✔️ Interface works over your local Wi-Fi network.

---

## 📦 Expected Outcomes

- 🔄 Real-time monitoring + automatic irrigation.
- 📱 Wireless access to control system behavior.
- 💧 Increased water efficiency and healthier plants.
- 🚜 Potential for scaling to greenhouses and farms.

---

## 🧠 Future Improvements

- 🤖 **AI/ML Integration**: Predictive irrigation based on weather & patterns.
- ☀️ **Solar Panel Support**: For energy-efficient, off-grid setup.
- 🗣️ **Voice Assistant Integration**: Alexa/Google voice commands.
- 📊 **Mobile App**: Push alerts, usage logs, sensor calibration, etc.

---

## 🛠️ Code Preview

```cpp
#define SOIL_SENSOR_PIN 32
#define RELAY_PIN 23
...
if (soilMoisturePercentage < 50) {
   pumpState = true;
} else {
   pumpState = false;
}
```

## 🧾 Full code is available in the repository ➡️ source_code.ino


## 📄 License
This project is open-source and available under the MIT License.

❤️ Like This Project?

⭐ Star this repository to support our work!

🐛 Found a bug? Feel free to open an issue!


---

✅ Let me know if you want me to:
```cpp
- Convert this into a downloadable `.md` or `.pdf` file,
- Add image placeholders or links,
- Write a Bengali version for your GitHub page or presentation.
```
