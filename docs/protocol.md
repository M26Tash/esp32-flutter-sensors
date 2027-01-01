# BLE protocol

The ESP32 acts as a BLE peripheral (GATT server) and exposes one service with
one characteristic. The app is the central: it scans, connects and subscribes.

## Advertising

| Property       | Value                                  |
|----------------|----------------------------------------|
| Device name    | `ESP32-Sensors`                        |
| Advertised UUID| `a1b2c3d4-0001-4000-8000-00805f9b34fb` |

The app should scan with a **service UUID filter** instead of matching the name.

## GATT

| Item                  | UUID                                   | Properties    |
|-----------------------|----------------------------------------|---------------|
| Service               | `a1b2c3d4-0001-4000-8000-00805f9b34fb` |               |
| State characteristic  | `a1b2c3d4-0002-4000-8000-00805f9b34fb` | Read, Notify  |

Notifications are enabled through the standard Client Characteristic
Configuration descriptor (`0x2902`).

## State payload

UTF-8 text, four comma-separated fields:

```
<temperature>,<humidity>,<dark>,<motion>
```

| Field         | Type                  | Meaning                                              |
|---------------|-----------------------|------------------------------------------------------|
| `temperature` | integer or `--`       | Degrees Celsius, rounded. `--` until the first valid DHT11 reading |
| `humidity`    | integer or `--`       | Relative humidity in percent, rounded. `--` until the first valid reading |
| `dark`        | `0` or `1`            | `1` = light sensor reports darkness                  |
| `motion`      | `0` or `1`            | `1` = PIR sensor reports motion                      |

Examples:

| Payload      | Meaning                                         |
|--------------|-------------------------------------------------|
| `23,45,0,1`  | 23 °C, 45 %, bright, motion detected            |
| `--,--,1,0`  | DHT11 not read yet, dark, no motion             |

## Behaviour

- The value is published **only when it changes**, so a client receives a
  notification per change, not a fixed-rate stream.
- The DHT11 is read every 2 seconds; the light and motion sensors are checked
  about every 20 ms.
- The PIR keeps its output high for a few seconds after motion (adjustable with
  the trimmer on the module), and it needs about a minute to warm up after
  power-on.
- The payload is at most 11 characters, which fits the default 20-byte
  notification size (MTU 23).
- The "dark" threshold is set with the trimmer on the light sensor module.
- Parsers must ignore extra fields after the fourth, so the protocol can grow
  without breaking older apps.

## Status LED (not part of the protocol)

| LED         | Meaning                        |
|-------------|--------------------------------|
| Blinking    | Advertising, waiting for a client |
| Solid       | A client is connected          |
