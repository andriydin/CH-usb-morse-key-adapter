# CH USB Morse Key Adapter — CH552G

**Firmware version: 1.01**

**Download firmware:** [ch_usb_morse_key_adapter_CH552G.hex](ch_usb_morse_key_adapter_CH552G.hex)

<p align="center">
  <img src="images/bootloader-pads.jpg" alt="Two USB bootloader pads marked with arrows" width="36%">
  <img src="images/adapter-02.jpg" alt="China Morse Keyer adapter, view 2" width="36%">
</p>

Keyboard firmware for the Chinese clone of the USB key/paddle adapter used with VBand. The adapter uses a WCH CH552G microcontroller. `morselink-alt` below is the name of the upstream firmware project, not the device.

**To enter bootloader mode:** Short the two pads marked by arrows beside the USB connector while plugging the adapter into the computer. The bootloader is available for only a few seconds, so select it in CHProg promptly.

## Origin and license

This project is a fork/modified version of [albinger/morselink-alt](https://github.com/albinger/morselink-alt), supplied as `morselink-alt-2.0.zip`. The upstream repository identifies the project as GPL-3.0; see its [license](https://github.com/albinger/morselink-alt/blob/main/LICENSE).

This fork was modified by andriydin on 2026-12-15. It changes the physical paddle inputs to P3.1/P3.0 (pins 7/8), sends only `[` and `]`, fixes keyboard mode, and adds a 5-sample contact debounce filter. The original README states that the author is not affiliated with AliExpress or Ham Radio Solutions and provides no warranty.

The CH552 board support uses the [CH55xDuino Arduino core](https://github.com/DeqingSun/ch55xduino) by Deqing Sun. The bundled USB HID helper in `src/userUsbHidKeyboardMouse/` also credits Deqing Sun. The upstream CH55xDuino repository is licensed under LGPL-2.1; see its [license](https://github.com/DeqingSun/ch55xduino/blob/ch55xduino/LICENSE).

## What it supports

- USB keyboard mode only; no mouse mode
- Set the computer's keyboard layout to English (US) so the HID keycodes produce `[` and `]` as intended.
- Dot paddle contact: CH552G pin 7 (P3.1) sends `[`; dash paddle contact: pin 8 (P3.0) sends `]`
- Both paddle contacts share the common ground/return. For a straight key, connect the switch between ground and the dot/left input (pin 7, P3.1). VBand Straight Key mode accepts either `[` or `]`.
- Works with VBand in Iambic/Paddle mode and with qFT8 CW using the default `[` and `]` paddle keys; no custom key mapping is needed. See the [qFT8 manual](https://qft8.com/manual/).
- In this firmware version, the board button is not used during normal operation. No button presses or startup key combinations are needed. After plugging in USB, allow about 3 seconds for startup.
- Contact debounce: 1 ms polling, 5 consecutive stable samples (about 4–5 ms).

## Chip

WCH CH552G, an 8-bit E8051 USB microcontroller in a 16-pin SOP-16 package, running at 24 MHz. The chip has 16 KB flash; the bootloader reports about 14 KB available for application code. See the [WCH CH552 datasheet](https://www.wch-ic.com/downloads/CH552DS1_PDF.html).

See [BUILD_INFO.md](BUILD_INFO.md) for build details.

## Flashing

For normal use, the adapter enumerates as a USB keyboard; no adapter driver is needed. In VBand, select Iambic/Paddle for paddles or Straight Key for a straight key. In qFT8, open the CW screen and use the adapter's default `[` and `]` paddle keys.

To program the chip, use the online [WCH USB Programmer (CHProg)](https://wagiminator.github.io/apps/chprog/) in a web browser. It is an online tool, so no programmer application needs to be installed. Windows requires the WinUSB driver described on that site's Driver setup section. macOS requires no driver.

1. Download [ch_usb_morse_key_adapter_CH552G.hex](ch_usb_morse_key_adapter_CH552G.hex), open CHProg in the browser, and select this file.
2. Click **Connect** on the site. The browser's device picker opens; it may be empty while the adapter is not in bootloader mode.
3. Bridge the two exposed pads beside the USB connector and plug the adapter into the computer. The bootloader device should then appear in the browser's device picker.
4. Select that device and click **Connect** in the picker. The firmware upload begins. Do this promptly: the bootloader connection window lasts only a few seconds.
5. When the upload completes, the connection will be closed. Unplug the adapter, then plug it in again without bridging the pads to start the newly flashed firmware normally.

If the bootloader times out before you connect, unplug the adapter and repeat steps 2–4. The programmer page credits its CHProg port as MIT-licensed; that license applies to the programmer, not to this firmware.
