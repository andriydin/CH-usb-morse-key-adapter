/*
  CH USB Morse Key Adapter — CH552G
  Fork of albinger/morselink-alt, modified by andriydin on 2026-12-15.
  Changes: bracket keyboard output, fixed keyboard mode, and 5-sample contact debounce.
  Distributed under GPL-3.0; see LICENSE.
*/

/*
  Install https://github.com/DeqingSun/ch55xduino in your arduino IDE

  select the board type as CH55xDuino as a CH552 and choose your com port.
  "Verify" the code in the arduino IDE before uploading
  You will need to unplug the USB device, hold down the physical button on the board and plug it back in with the button held while the arduino upload is in progress.
  Timing is everything.  If it times out you didn't get it unplugged and plugged in with the button pressed fast enough.  Try again!  Once you have done it the first time it will be easier when you need to reload again.

  This code works for me using "https://hamradio.solutions/vband/"  No warranty, guarantees or support implied or granted!  Use at your own risk!

  If you don't already own the device for this it would be better to purchase the proper device from the store link on "https://hamradio.solutions/vband/"

  I am not affiliated with hamradio solutions nor do I represent them.
*/


/*
  CH552 iambic paddle / straight key -> USB HID

  Dot paddle  (P3.1 / physical pin 7)
    Keyboard mode: [
    Mouse mode:    Left mouse button

  Dash paddle (P3.0 / physical pin 8)
    Keyboard mode: ]
    Mouse mode:    Right mouse button

  Keyboard mode is fixed so startup paddle state cannot select mouse mode.

  Startup sequence:
    1. Sample inputs and select mode.
    2. Initialize USB HID.
    3. Wait 3 seconds.  (if using a straight key that shorts the 'ring' on the jack plug in your key after pluggin in USB to be in keyboard mode)
    4. Capture current input states as the initial baseline.
    5. Begin normal operation.
*/

#ifndef USER_USB_RAM
#error "Compile with a USER USB setting"
#endif

#include "src/userUsbHidKeyboardMouse/USBHIDKeyboardMouse.h"

#define PADDLE_DIT_PIN 31  // CH552 P3.1, physical pin 7 on CH552G SOP-16
#define PADDLE_DAH_PIN 30  // CH552 P3.0, physical pin 8 on CH552G SOP-16

#define KEY_LEFT_BRACKET  '['
#define KEY_RIGHT_BRACKET ']'

bool mouseMode = false;

bool leftWasPressed = false;
bool rightWasPressed = false;
uint8_t leftDebounceCount = 0;
uint8_t rightDebounceCount = 0;

#define DEBOUNCE_SAMPLES 5


void setup() {
  // Configure both inputs with internal pull-ups.
  pinMode(PADDLE_DIT_PIN, INPUT_PULLUP);
  pinMode(PADDLE_DAH_PIN, INPUT_PULLUP);

  // Allow the inputs to settle.
  delay(30);

  // This build always sends keyboard keys.
  mouseMode = false;

  // Initialize USB HID.
  USBInit();

  // Allow 3 seconds for key connection or settling.
  // Mode selection is already locked.
  delay(3000);

  // Treat the current input states as the released baseline.
  // No HID press is generated solely because an input is LOW.
  leftWasPressed = (P3_1 == 0);
  rightWasPressed = (P3_0 == 0);
}


void loop() {
  bool leftPressed = (P3_1 == 0);
  bool rightPressed = (P3_0 == 0);

  if (mouseMode) {
    // Left input -> left mouse button.
    if (leftPressed != leftWasPressed) {
      if (++leftDebounceCount >= DEBOUNCE_SAMPLES) {
        leftWasPressed = leftPressed;
        leftDebounceCount = 0;
        if (leftPressed) Mouse_press(MOUSE_LEFT);
        else Mouse_release(MOUSE_LEFT);
      }
    } else {
      leftDebounceCount = 0;
    }

    // Right input -> right mouse button.
    if (rightPressed != rightWasPressed) {
      if (++rightDebounceCount >= DEBOUNCE_SAMPLES) {
        rightWasPressed = rightPressed;
        rightDebounceCount = 0;
        if (rightPressed) Mouse_press(MOUSE_RIGHT);
        else Mouse_release(MOUSE_RIGHT);
      }
    } else {
      rightDebounceCount = 0;
    }
  } else {
    // Dot input -> [ (HID usage 0x2F; US keyboard layout).
    if (leftPressed != leftWasPressed) {
      if (++leftDebounceCount >= DEBOUNCE_SAMPLES) {
        leftWasPressed = leftPressed;
        leftDebounceCount = 0;
        if (leftPressed) Keyboard_press(KEY_LEFT_BRACKET);
        else Keyboard_release(KEY_LEFT_BRACKET);
      }
    } else {
      leftDebounceCount = 0;
    }

    // Dash input -> ] (HID usage 0x30; US keyboard layout).
    if (rightPressed != rightWasPressed) {
      if (++rightDebounceCount >= DEBOUNCE_SAMPLES) {
        rightWasPressed = rightPressed;
        rightDebounceCount = 0;
        if (rightPressed) Keyboard_press(KEY_RIGHT_BRACKET);
        else Keyboard_release(KEY_RIGHT_BRACKET);
      }
    } else {
      rightDebounceCount = 0;
    }
  }

  delay(1);
}

