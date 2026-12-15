# CH USB Morse Key Adapter — CH552G

Firmware version: 1.01

Firmware source for the CH552G-based Chinese clone of the VBand USB key/paddle adapter. The compiled firmware is distributed separately as `ch_usb_morse_key_adapter_CH552G.hex`.

- Dot paddle: P3.1, physical pin 7; outputs `[` only
- Dash paddle: P3.0, physical pin 8; outputs `]` only
- USB keyboard mode only; no mouse mode. The board button is unused during normal operation.
- Paddle mode: `[` is dit, `]` is dah. A straight key on pin 7/P3.1 (dit/left) works with VBand and qFT8; VBand Straight Key mode also accepts the other bracket key.
- qFT8 CW accepts the default `[` and `]` keyboard paddle keys.
- No startup button presses or key combinations are required; allow about 3 seconds after plugging in USB.
- Input sampling: 1 ms; a state change must remain stable for 5 samples (about 4–5 ms) to reject contact bounce.
- Chip: WCH CH552G, 8-bit E8051 USB MCU, 16 KB flash; bootloader reports about 14 KB available to the application
- Board: CH55xDuino CH552
- USB setting: USER CODE w/ 148B USB RAM
- Clock: 24 MHz internal
- Bootloader: select the HEX in CHProg and click Connect first; bridge the two exposed pads beside USB while plugging in, then select the detected device and click Connect promptly. After flashing, unplug and reconnect without bridging the pads.
- Built with CH55xDuino MCS51 core 0.0.26 by Deqing Sun and SDCC 4.6.0. The bundled USB HID helper credits Deqing Sun; see the project README for the upstream repository and license.

The build emitted the CH55xDuino linker warning that CSEG starts at odd address `0x0149`; test the firmware on the device before relying on precise timing.
