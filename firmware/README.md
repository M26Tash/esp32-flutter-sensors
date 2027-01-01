# Firmware

Arduino sketch for an ESP32 dev board. It publishes sensor values over BLE.
Payload format and UUIDs: [docs/protocol.md](../docs/protocol.md).

## Hardware

- ESP32 dev board (ESP32 Dev Module, CP2102 USB-UART)
- DHT11 temperature and humidity sensor
- Light sensor module with an LM393 comparator (digital output)
- HC-SR501 PIR motion sensor
- 1 LED and a 220 ohm resistor (status LED)
- Breadboard and jumper wires

## Wiring

| Part                 | Part pin | ESP32 pin           |
|----------------------|----------|---------------------|
| DHT11                | S        | D27                 |
| DHT11                | middle   | 3V3                 |
| DHT11                | -        | GND                 |
| Light sensor module  | DO       | D34                 |
| Light sensor module  | VCC      | 3V3                 |
| Light sensor module  | GND      | GND                 |
| HC-SR501 PIR         | OUT      | D32                 |
| HC-SR501 PIR         | VCC      | VIN (5 V)           |
| HC-SR501 PIR         | GND      | GND                 |
| Status LED (+ 220 ohm) | anode  | D4                  |
| Status LED           | cathode  | GND                 |

The PIR output is 3.3 V, so it can go straight to a GPIO. The PIR needs 5 V
on VIN, which is available while the board is powered over USB.

## Build and flash

1. Install the Arduino IDE 2 and the **esp32 by Espressif Systems** board
   package.
2. Install the libraries **DHT sensor library** and **Adafruit Unified Sensor**
   (both by Adafruit).
3. Select the board **ESP32 Dev Module** and the right COM port.
4. Open `esp32_sensors/esp32_sensors.ino` and upload. If the upload stalls at
   "Connecting...", hold the BOOT button on the board until it starts.
5. Open the Serial Monitor at 115200 baud. You should see lines such as
   `23,45,0,0`.

## Tuning

- `DARK_LEVEL`: set to `LOW` if dark and bright are swapped on your module.
- The trimmer on the light module sets the darkness threshold (multi-turn,
  it takes several turns to notice a change).
- The two trimmers on the PIR set sensitivity and hold time.
