# M5 MIDI Heartopia - MIDI to USB Keyboard Converter

*English | [日本語](README.ja.md)*

![Photo](photo.jpg)

M5Stack-based MIDI to USB Keyboard converter that translates MIDI note inputs into keyboard key presses.

> [!IMPORTANT]
> This is an unofficial third-party project and is not affiliated with, endorsed by, or sponsored by XD Entertainment Pte Ltd. This project does not interact with or modify any game software. It is a hardware controller that converts MIDI input to standard keyboard output for general use. Users are responsible for ensuring their use complies with all applicable terms of service.

## Features

- **Controller Type**: USB Keyboard
- **MIDI Note Mapping**: Maps MIDI notes to keyboard keys
- **Settings Menu System**: Navigate settings with Button B, adjust values with Buttons A/C
- **Mapping Switch**: Multiple keyboard mappings
- **Base Note Configuration (Transpose)**: Set the base note in octave units (C1-C5), allowing you to play in different key ranges
- **Expand Mode**: Notes outside the range are folded back into the playable range
- **Sustain Pedal Support**: MIDI sustain pedal (CC64) is supported for sustained note playback

## Hardware Requirements

- M5Stack CoreS3
- Unit MIDI (https://docs.m5stack.com/en/unit/Unit-MIDI)
  - or MIDI Unit for GROVE by necobit (https://necobit.booth.pm/items/5806265)

## Connection Diagram

```mermaid
graph TD
    A[MIDI Source Device<br/>🎹 Keyboard/Controller]
    B[MIDI Unit]
    C[M5Stack Device<br/>🖥️]
    D[Target Device<br/>💻 Android/iOS]

    A ---|MIDI Cable| B
    B ---|GROVE Cable| C
    C ---|USB Cable| D

    style A fill:#e1f5fe
    style B fill:#f3e5f5
    style C fill:#e8f5e8
    style D fill:#fff3e0
```

### Connection Details

- Connect MIDI source (keyboard, controller, etc.) to MIDI Unit via standard MIDI cable
- Connect MIDI Unit to M5Stack's built-in GROVE port using GROVE cable
- Connect M5Stack to the target device via USB cable

## Installation

1. Install [PlatformIO](https://platformio.org/)
2. Clone this repository
3. **Important**: Ensure the M5Stack device is in Download Mode before uploading (see https://docs.m5stack.com/en/core/CoreS3)
4. Build and upload to your M5Stack device

## Build Environment

- `M5Stack-CoreS3-USB-KEYBOARD` - M5Stack CoreS3 with USB keyboard

## Building and Uploading

```bash
# Build
pio run -e M5Stack-CoreS3-USB-KEYBOARD

# Upload to device
pio run -t upload -e M5Stack-CoreS3-USB-KEYBOARD

# Monitor serial output
pio device monitor

# Clean build
pio run -t clean
```

## Usage

### Basic Operation

1. **Hardware Setup**: Connect MIDI Unit for GROVE to M5Stack's GROVE PORT.A
   - M5Stack Basic: RX=22, TX=21
   - M5Stack Core2: RX=33, TX=32
   - M5Stack CoreS3: RX=1, TX=2
2. **Power On**
3. **Connect Keyboard**: Connect M5Stack to the target device via USB cable

### Controls

- **Button A**: Decrease current setting value (when a setting is selected)
- **Button B**: Cycle through settings (None → Mapping → Base Note → Expand → Sustain → None...)
- **Button C**: Increase current setting value (when a setting is selected)

#### Settings Menu

- **None**: Initial state - A/C buttons are disabled, press B to select a setting
- **Mapping**: Switch between mapping modes (1-2) using A/C buttons
- **Base Note**: Set the base note - adjustable in octave units (C1-C5) using A/C buttons
- **Expand**: Toggle expand mode (ON/OFF) using A/C buttons - when enabled, notes outside the range are folded back into the playable range
- **Sustain**: Toggle sustain mode (ON/OFF) using A/C buttons - when enabled, MIDI sustain pedal (CC64) is active

### MIDI Note Mapping

The system maps 37 MIDI notes (3 octaves + 1) to keyboard keys:

- **Note Range**: C3 to C6 (MIDI notes 48-84) by default
- **Mapping**: Mapping with 15, 22 keys or 22 keys (with semitones)
- **Base Note**: Set the base note in octave units to shift the entire range
- **Expand Mode**: When enabled, notes outside the range are folded back into the playable range

## Compatibility

### USB Keyboard

- **Tested devices**: Android 16: Google Pixel 7a, iOS 26: Apple iPad (10th gen.)

### Compatibility Summary

| Device | USB Keyboard |
|--------|--------------|
| Android 16: Google Pixel 7a | ✅ |
| iOS 26: Apple iPad (10th gen.) | ✅ |

> [!NOTE]
> Latency may occur on iPad.

## Acknowledgments

This project was inspired by and references the following works by おにぎり ([@onigiri-uma2](https://github.com/onigiri-uma2)):

- [Midi2XInput](https://github.com/onigiri-uma2/Midi2XInput)
- [Midi2Switch](https://github.com/onigiri-uma2/Midi2Switch)

Special thanks for the valuable insights and implementations that helped make this project possible.

## Trademarks

The following trademarks and registered trademarks are the property of their respective owners:

- M5Stack® is a trademark of M5Stack Technology Co., Ltd.
- PlatformIO® is a trademark of PlatformIO Labs
- Apple®, iOS®, and iPad® are trademarks of Apple Inc.
- Microsoft® and Windows® are trademarks of Microsoft Corporation
- Android® and Google Pixel® are trademarks of Google LLC

This project is not affiliated with or endorsed by any of the trademark owners mentioned above.

## License

This project is open source. See the license file for details.
