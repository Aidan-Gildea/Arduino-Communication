# Custom Microcontroller Communication Protocols

GPIO-based custom communication protocols between two microcontrollers. Using direct port manipulation, pin change niterrupts and separate clock/data/reply lines, you can drive RGB LEDs and NeoPixel rings. 

## Projects

| Folder | Role | Summary |
|---|---|---|
| [`Relayer/`](Relayer/) | sender | Bus-master that streams structured `[id][type][length][data]` commands over a clocked data line and reads a 1-byte reply. |
| [`Blink/`](Blink/) | receiver | Timed (self-clocked) receiver that decodes 32-bit command words and drives analog RGB pins and NeoPixels. |
| [`PWMSpeaker/`](PWMSpeaker/) | sender | Encodes each character as the *width* of a HIGH pulse and uses direct port writing + bitwise operations to communicate. |
| [`PWMCommunication/`](PWMCommunication/) | receiver | Uses rising/falling-edge interrupts to measure each pulse width and convert it back into a character. |
| [`EEPROMWriter/`](EEPROMWriter/) | utility | Writes a device address/ID into EEPROM so a receiver board knows its identity on the bus before its real firmware is flashed -> supports multiple devices on a single bus |

## Protocol pairs

- **Command bus** — `Relayer` (sender) ↔ `Blink` (receiver): a custom instruction based format for controlling LEDs/NeoPixels remotely.
- **Character link** — `PWMSpeaker` (sender) ↔ `PWMCommunication` (receiver): text transmission via pulse-width modulation.

> **Note:** these are evolving experiments — the two halves of each pair were written across different iterations and may not currently round-trip without aligning their timing/scaling constants.

## Building and running firmware

Each folder is a PlatformIO project. In order to run project: 

1. install platformio extension vscode
2. From a project directory:

```sh
pio run            # build
pio run -t upload  # flash to the connected board
pio device monitor # open the serial monitor
```
