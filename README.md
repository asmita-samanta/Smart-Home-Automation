# Arduino-Based Smart Home Automation

An IoT lab prototype built on **Arduino UNO** that monitors ambient temperature using a **DHT11** sensor and light intensity using an **LDR**, displays live readings on a **16×2 I2C LCD**, drives an automatic night light (**White LED**), and controls a **DC motor fan** via an active-LOW **relay module** with hysteresis[cite: 14, 15, 16, 17, 18, 19].

**Course:** EC(CS)-391 — Internet of Things Lab (December 2026)  
**Department:** Electronics and Communication Engineering, Asansol Engineering College (Affiliated to MAKAUT)  
**Guide:** Mr. Intekhab Hussain (Professor)  
**Group-05:**
- Argha Sadhu (`108250600042`)
- Arindam Ghosh (`108250600043`)
- Aritra Bhui (`108250600044`)
- Arpan Gatait (`108250600048`)
- Arpita Mondal (`108250600050`)
- Asmita Samanta (`108250600059`)[cite: 15]

---

## Features

- **Temperature & Fan Control (with Hysteresis):** Reads DHT11 every 2.5 seconds (`DHT_INTERVAL = 2500` ms); turns the fan **ON** at `>= 21.0 °C` and **OFF** at `<= 18.0 °C` to reduce rapid switching[cite: 16, 17, 18, 19].
- **Automatic Night Lighting:** Uses `LDR_PIN` (`A0`) with `DARK_THRESHOLD = 400` to toggle the white LED[cite: 17, 19].
- **Status Indicators:** Green LED indicates fan ON, Red LED indicates fan OFF (active-LOW relay logic: `RELAY_ON = LOW`, `RELAY_OFF = HIGH`)[cite: 17, 19].
- **16×2 I2C LCD Readout:** Displays live temperature (`0x27`), LDR value, and fan state with padding to avoid leftover characters[cite: 17, 19].

---

## Components & Pinout

| Component | Connection / Pin | Function |
| :--- | :--- | :--- |
| Arduino UNO | USB / logic supply | Main microcontroller and control unit |
| DHT11 Sensor | Pin `2` (`DHTPIN`) | Ambient temperature sensing |
| LDR (Photoresistor) | `A0` (`LDR_PIN`) | Day/night ambient light sensing |
| 16×2 I2C LCD | I2C address `0x27` | Real-time temperature and status display |
| Relay Module | Pin `7` (`RELAY_PIN`) | Electrically isolated switching for DC motor |
| Green LED | Pin `8` (`GREEN_LED`) | Fan-ON indicator |
| Red LED | Pin `9` (`RED_LED`) | Fan-OFF / standby indicator |
| White LED | Pin `6` (`WHITE_LED`) | Automatic night-light indicator |
| DC Motor + External Supply | Relay-switched load | Cooling fan powered by independent supply |
| Resistors & Breadboard | Current limiting / divider | LED protection and LDR voltage divider |[cite: 16, 17, 18, 19]

*(Note: The PDF component table mentions 220Ω and 10Ω resistors—double-check your LDR voltage-divider resistor value during hardware assembly[cite: 16].)*

---

## Setup & Usage

1. Install the **Arduino IDE** and the **LiquidCrystal_I2C** and **DHT sensor** libraries[cite: 17].
2. Wire the sensors, LEDs, I2C LCD (`0x27`), and relay module to the Arduino UNO, keeping the DC motor on its separate external power supply[cite: 16, 17, 18, 19].
3. Open the sketch from `ARDUINO-BASED SMART HOME AUTOMATION.pdf` (or save it as your `.ino` file) and upload it to the board[cite: 14, 17, 18, 19].
4. Adjust `DARK_THRESHOLD`, `FAN_ON_TEMP`, and `FAN_OFF_TEMP` if your room's ambient temperature differs from the lab's presentation thresholds[cite: 17].

---

## Repository Contents

- `ARDUINO-BASED SMART HOME AUTOMATION.pdf` — Lab presentation, component list, and Arduino sketch[cite: 14, 15, 16, 17, 18, 19].
- `README.md` — Project documentation.
