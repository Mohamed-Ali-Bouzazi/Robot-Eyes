# Robot Eyes Keychain (ESP32)

Animated robot eyes on a 1.3" OLED, running on a classic ESP32 dev board.

This is an ESP32 port of the [Robot Eyes Keychain guide by varcar](https://varcar.github.io/roboeyes-keychian-buddy/), which was made for the Seeed XIAO ESP32-C3. Eye animations come from the [FluxGarage RoboEyes](https://github.com/FluxGarage/RoboEyes) library.

## Features

- Eyes blink and look around on their own
- **BOOT** button: happy, curious, annoyed, sad
- **RST/EN** button: restarts and shows the next face (saved in flash)
- Each face lasts 2.5 seconds, then returns to idle

## Parts

- ESP32 dev board (ESP32-WROOM-32)
- 1.3" I2C OLED, SH1106, 128x64
- 4 jumper wires
- USB data cable

## Wiring

![Wiring diagram](wiring.svg)

| OLED | ESP32   |
|------|---------|
| VCC  | 3V3     |
| GND  | GND     |
| SDA  | GPIO21  |
| SCL  | GPIO22  |

## Upload

1. In the Arduino IDE, install **esp32** by Espressif from Boards Manager.
2. Install these libraries: **Adafruit GFX Library**, **Adafruit SH110X**, **Adafruit BusIO** and **FluxGarage RoboEyes**.
3. Select the board **ESP32 Dev Module** and your port.
4. Open `robot_eyes_esp32.ino` and click Upload. If it stays on "Connecting...", hold BOOT until the upload starts.

The Arduino IDE may ask to move the sketch into a folder named `robot_eyes_esp32`. Click OK.

## Troubleshooting

| Problem | Try this |
|---------|----------|
| Blank screen | Check the four wires. Open Serial Monitor at 115200 and press RST/EN. |
| "SH1106 not found" | Check SDA and SCL, or change `0x3C` to `0x3D` in the sketch. |
| "redefinition of ..." | The code is in the sketch twice. Keep one copy. |
| No port | Use a data cable and install the CP210x or CH340 driver. |

## Customize

Change `EMOTION_HOLD_MS` to make each face last longer or shorter.
