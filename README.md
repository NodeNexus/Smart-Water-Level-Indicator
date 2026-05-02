# Water level alarm

Beeps before the tank overflows, and tells you when its own sensor has failed.

**[Try it in your browser](https://nodenexus.github.io/Smart-Water-Level-Indicator/)**

[![Water level alarm, shown in its browser demo](https://nodenexus.github.io/Smart-Water-Level-Indicator/preview.png)](https://nodenexus.github.io/Smart-Water-Level-Indicator/)

## What it does

- Sounds the alarm at 90% and clears it below 85%, so ripples do not toggle it.
- Beeps for one minute, then leaves only the LED on.
- Blinks the LED briefly every two seconds when the sensor stops answering.
- Prints the level twice a second over USB.

## Parts

- ESP8266 board (NodeMCU or Wemos D1 mini)
- HC-SR04 ultrasonic sensor
- 1 kΩ and 2 kΩ resistor
- Active buzzer
- LED with a 220 Ω resistor

## Wiring

| Part | Pin | Board | Note |
|---|---|---|---|
| HC-SR04 | TRIG | D5 |  |
| HC-SR04 | ECHO | D6 | through a 1 kΩ / 2 kΩ divider, the sensor answers at 5 V |
| Buzzer | + | D7 |  |
| LED | + | D8 |  |

HC-SR04 to 5 V (VIN), all grounds together.

## Build it

1. Measure from the sensor to the water, empty and full, and set `EMPTY_CM` and `FULL_CM`.
2. Open `waterlevel.ino` in the Arduino IDE, choose the board **NodeMCU 1.0** and upload.

It needs no extra libraries.

## Settings

At the top of `waterlevel.ino`:

| Setting | Default | What it does |
|---|---|---|
| `EMPTY_CM`, `FULL_CM` | 100, 10 | Sensor to water, empty and full. |
| `ALARM_PCT`, `CLEAR_PCT` | 90, 85 | Levels that start and end the alarm. |
| `BEEP_FOR_MS` | 60000 | How long it beeps before it goes quiet. |

## Tested

The sketch compiles for the **NodeMCU 1.0** (esp8266:esp8266 3.1.2), and GitHub compiles it again on every push. The code was rewritten in December 2026 and has not run on a real board since. Check the wiring and try it without a load first.

## Good to know

- It warns but does not switch anything. For a pump that stops by itself see [Water-Tank-Level-Indicator](https://github.com/NodeNexus/Water-Tank-Level-Indicator).

## Licence

[MIT](LICENSE)
