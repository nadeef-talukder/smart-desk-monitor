# Smart Desk Environment Monitor


An Arduino Uno project that monitors the environment around a desk: temperature, humidity and light. It shows the readings on an LCD, raises a warning when it gets too hot and streams data to a laptop where Python logs and plots it.

## Features

* Temperature and humidity from a DHT11
* Light level from a photoresistor, classified DARK / NORMAL / BRIGHT
* LCD1602 display with three screens, cycled by a push button:

  1. Temperature and humidity
  2. Raw light value and label
  3. Min / max temperature since boot
* Over-temperature alarm (LED + one short buzzer beep) with hysteresis, so it doesn't chatter at the threshold
* Non-blocking timing (`millis()`), so the button responds instantly
* CSV output over serial, plus Python scripts to log and plot it

## Hardware

|Part|Notes|
|-|-|
|Elegoo UNO R3||
|DHT11 module (3-pin)|pull-up resistor already on the module|
|LCD1602|4-bit mode|
|10k potentiometer|LCD contrast|
|Photoresistor + 10k resistor|voltage divider|
|LED + 220 ohm resistor|warning light|
|Active buzzer|alert beep|
|Push button|cycles LCD screens|
|Breadboard + jumper wires||

## Pin map

|Arduino pin|Connected to|
|-|-|
|D2|DHT11 signal|
|D3|Warning LED (via 220 ohm)|
|D4|Active buzzer +|
|D5|Push button (other side to GND)|
|D7|LCD RS (pin 4)|
|D8|LCD E (pin 6)|
|D9|LCD D4 (pin 11)|
|D10|LCD D5 (pin 12)|
|D11|LCD D6 (pin 13)|
|D12|LCD D7 (pin 14)|
|A0|Photoresistor / 10k divider midpoint|
|5V / GND|Power rails|

LCD fixed connections: pin 1 (VSS) to GND, pin 2 (VDD) to 5V, pin 3 (V0) to potentiometer middle leg, pin 5 (RW) to GND, pin 15 (A) to 5V through 220 ohm, pin 16 (K) to GND.

## Arduino setup

1. Install the Arduino IDE.
2. Install the **DHT sensor library** (Adafruit) and **Adafruit Unified Sensor** from Library Manager. `LiquidCrystal` is built in.
3. Open `smart\_desk\_monitor/smart\_desk\_monitor.ino`, select Board: Arduino Uno and your port, and upload.
4. Tune the constants at the top of the sketch (`TEMP\_ON`, `TEMP\_OFF`, `DARK\_MAX`, `BRIGHT\_MIN`) to your room.

## Serial output format

One line per sample, every 2 seconds:

```
24.3,46,723
```

That is `temperature\_C,humidity\_percent,light\_raw`. Lines starting with `#` are debug messages and are ignored by the logger.

## Python logging and plotting

```bash
cd python
python -m venv .venv
source .venv/bin/activate        # Windows: .venv\\Scripts\\activate
pip install -r requirements.txt

# close the Arduino Serial Monitor first, then:
python logger.py --port COM3     # Mac/Linux: /dev/ttyACM0 or /dev/cu.usbmodem...

# later, plot what you logged:
python plot.py data/log.csv
python plot.py data/log.csv --save plot.png
```

## Notes and limitations

* The DHT11 is about +/-2 C and +/-5% humidity. Good for trends, not precision.
* The light value is raw ADC (0-1023) and depends on your resistor and room. Converting it to lux needs per-sensor calibration.
* Keep the DHT11 away from the Arduino's voltage regulator and your laptop's exhaust vent.

## Ideas for next steps

* Calibrate the photoresistor against a phone lux meter and display approximate lux
* Moving-average smoothing on the light reading
* Log for 24 hours and look at how your desk's temperature changes through the day
* Replace the DHT11 with a DHT22 or BME280 for better accuracy

## License

MIT

![Working setup](working_setup.jpeg)
![Working setup](working_tempsensor.jpeg)


