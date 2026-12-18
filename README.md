# Smart Desk Environment Monitor

An Arduino Uno–based embedded system that measures temperature, humidity and ambient light, displays live readings on an LCD1602, triggers an over-temperature alarm and streams sensor data to a PC for logging and analysis.

![Working prototype](working_setup.jpeg)

## Features

- DHT11 temperature and humidity measurements.
- Analog photoresistor readings classified as DARK, NORMAL or BRIGHT.
- Three LCD screens selected by a debounced push button: live temperature/humidity, light reading, and minimum/maximum temperature since boot.
- LED and active buzzer alarm with hysteresis: alarm turns on above 28 °C and off below 27 °C.
- Millisecond-based scheduling using `millis()`: 2-second sampling, 50 ms button debounce and 200 ms buzzer pulse.
- UART serial CSV output at 9600 baud, with Python logging and plotting tools.

## System overview

```mermaid
flowchart LR
    DHT[DHT11] --> MCU[Arduino Uno]
    LDR[Photoresistor divider] --> MCU
    SW[Push button] --> MCU
    MCU --> LCD[LCD1602]
    MCU --> Alarm[LED and buzzer]
    MCU -->|USB serial| Logger[Python logger]
    Logger --> CSV[(CSV log)]
    CSV --> Plot[Matplotlib plots]
```

## Hardware

| Component | Purpose |
|---|---|
| Elegoo UNO R3 | Microcontroller platform |
| DHT11 module (3-pin) | Temperature and humidity; module pull-up documented |
| LCD1602 | 4-bit parallel display |
| 10 kΩ potentiometer | LCD contrast |
| Photoresistor + 10 kΩ resistor | Analog light-sensing voltage divider |
| LED + 220 Ω resistor | Visual alarm |
| Active buzzer | Audible alarm |
| Push button | Select display screen |
| 220 Ω resistor | LCD backlight |
| Breadboard and jumper wires | Prototype interconnections |

### Circuit schematic

![Net-labeled circuit schematic](docs/circuit-schematic.svg)

[View full-size schematic](docs/circuit-schematic.svg)

The schematic is reconstructed from the firmware and original wiring notes, not a physically verified as-built drawing. The LDR high-side orientation is inferred from the firmware's increasing-light threshold. DHT11 pin order and buzzer current rating/wiring must be checked against the actual modules before using this as a wiring reference.

### Pin map

| Arduino pin | Connected to |
|---|---|
| D2 | DHT11 data |
| D3 | Warning LED via 220 Ω resistor |
| D4 | Active buzzer positive terminal |
| D5 | Push button to GND (internal pull-up) |
| D7 | LCD RS (pin 4) |
| D8 | LCD E (pin 6) |
| D9 | LCD DB4 (pin 11) |
| D10 | LCD DB5 (pin 12) |
| D11 | LCD DB6 (pin 13) |
| D12 | LCD DB7 (pin 14) |
| A0 | Photoresistor divider midpoint |
| 5V / GND | Power rails |

LCD fixed connections: pin 1 (VSS) to GND; pin 2 (VDD) to +5V; pin 3 (V0) to the contrast potentiometer wiper; pin 5 (RW) to GND; pin 15 (A) to +5V through 220 Ω; pin 16 (K) to GND. DB0–DB3 are unused.

## Arduino setup

1. Install the Arduino IDE.
2. Install the Adafruit **DHT sensor library** and **Adafruit Unified Sensor** from Library Manager. The `LiquidCrystal` library is built in.
3. Open [smart_desk_monitor.ino](smart_desk_monitor/smart_desk_monitor.ino).
4. Select **Arduino Uno** and the connected serial port, then upload the sketch.
5. Adjust `TEMP_ON`, `TEMP_OFF`, `DARK_MAX` and `BRIGHT_MIN` for your environment if needed.

## Serial output

One CSV line is emitted approximately every two seconds when the sensor sample is valid:

```text
24.3,46,723
```

Fields: temperature in °C, relative humidity in percent, and raw light ADC value (0–1023). Lines starting with `#` are debug messages and are ignored by the logger.

## Python logging and plotting

From the repository root, on Windows PowerShell:

```powershell
cd python
py -m venv .venv
.\.venv\Scripts\Activate.ps1
python -m pip install -r requirements.txt
```

On Linux/macOS, use `python3 -m venv .venv` and `source .venv/bin/activate` instead.

Close the Arduino Serial Monitor before opening the logger. Replace COM3 with your actual serial port:

```bash
python logger.py --port COM3
```

On Linux/macOS use the appropriate serial device (e.g. /dev/ttyACM0). The logger writes timestamped rows to `data/log.csv` by default. Press Ctrl+C to stop logging.

Display or export the recorded graphs:

```bash
python plot.py data/log.csv
python plot.py data/log.csv --save plot.png
```

## Repository structure

```text
smart-desk-monitor/
├── docs/
│   └── circuit-schematic.svg
├── python/
│   ├── logger.py
│   ├── plot.py
│   └── requirements.txt
├── smart_desk_monitor/
│   └── smart_desk_monitor.ino
├── working_setup.jpeg
├── working_tempsensor.jpeg
├── .gitignore
├── LICENSE
└── README.md
```

## Prototype

![Temperature sensor and working prototype](working_tempsensor.jpeg)

## Limitations and future work

- DHT11 is suitable for monitoring trends, not precision measurement.
- The photoresistor provides a raw ADC value; lux estimation requires calibration.
- On a DHT11 read failure, the firmware skips the sample; the display can retain the last valid reading.
- The Python logger does not automatically reconnect after a serial disconnection.
- Long-duration reliability, timing and calibration have not been quantitatively validated.

Future improvements include a 24-hour data collection experiment, light sensor calibration and more robust fault handling.

## License

[MIT](LICENSE)
