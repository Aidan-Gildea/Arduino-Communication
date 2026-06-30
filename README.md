# EECS2 — Custom Microcontroller Communication Protocols

A collection of embedded experiments in sending data between two microcontrollers over raw GPIO pins without Serial/I²C/SPI . Each Protocol built by hand out of direct port writes (`PORTC` manipulation), pin-change interrupts, and multi-wire signaling (separate clock/data/reply lines), with the end goal of one board sending commands that another board uses to drive RGB LEDs and NeoPixel rings. 

Built with [PlatformIO](https://platformio.org/) for ATmega (Arduino Uno) and ATmega32U4 (Adafruit ItsyBitsy) targets. The projects form two **sender ↔ receiver pairs**, each exploring a different physical-layer encoding, plus a supporting EEPROM utility.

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
