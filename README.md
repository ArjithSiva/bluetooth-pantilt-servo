# 06 — Bluetooth Pan-Tilt Servo Control

Two SG90 servos mounted as a pan-tilt bracket (e.g. for a phone/laser pointer holder),
controlled from your phone over Bluetooth by sending simple text commands.

## Parts used
- Arduino Uno R3
- HC-05 Bluetooth module
- 2x SG90 micro servo

## Libraries
- `Servo` (built-in)
- `SoftwareSerial` (built-in)

## Wiring

| HC-05 | Arduino Uno |
|---|---|
| VCC | 5V |
| GND | GND |
| TXD | D2 |
| RXD | D3 (voltage divider recommended, see project 05 note) |

| Pan servo | Arduino Uno |
|---|---|
| Signal | D5 |
| VCC | 5V |
| GND | GND |

| Tilt servo | Arduino Uno |
|---|---|
| Signal | D6 |
| VCC | 5V |
| GND | GND |

> Two SG90s can spike current when starting to move. If they twitch/reset the Arduino,
> power both servos from an external 5V/1A supply and share GND with the Arduino instead of
> using the Uno's onboard 5V pin.

## Commands (send from Bluetooth terminal app)
- `w` — tilt up
- `s` — tilt down
- `a` — pan left
- `d` — pan right
- `c` — center both servos

## How it works
Each keypress nudges the target servo's angle by a fixed step (5°) and re-writes it,
clamped between 0–180°. `c` resets both to 90° (center).

## Upload
Select Board: "Arduino Uno". Disconnect HC-05 RX/TX during upload, reconnect after.
