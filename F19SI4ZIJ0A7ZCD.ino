#include "Adafruit_TinyUSB.h"

// ================= BOTÕES =================

#define NUM_BUTTONS 9

const uint8_t buttons[NUM_BUTTONS] = {
  1,2,3,
  4,5,6,
  7,8,9
};

const uint8_t keys[NUM_BUTTONS] = {
  HID_KEY_F13,
  HID_KEY_F14,
  HID_KEY_F15,
  HID_KEY_F16,
  HID_KEY_F17,
  HID_KEY_F18,
  HID_KEY_F19,
  HID_KEY_F20,
  HID_KEY_F21
};

// ================= ENCODER =================

#define ENCODER_CLK 20
#define ENCODER_DT 18
#define ENCODER_BTN 19

volatile int8_t encoderDelta = 0;
bool lastCLK;

// ================= HID =================

Adafruit_USBD_HID usb_hid;

uint8_t const desc_hid_report[] = {
  TUD_HID_REPORT_DESC_KEYBOARD(HID_REPORT_ID(1)),
  TUD_HID_REPORT_DESC_CONSUMER(HID_REPORT_ID(2))
};

// ================= FUNÇÕES =================

void sendKey(uint8_t keycode) {

  uint8_t keyReport[6] = { keycode, 0,0,0,0,0 };

  usb_hid.keyboardReport(
    1,
    0,
    keyReport
  );

  delay(5);

  usb_hid.keyboardRelease(1);
}

void sendConsumer(uint16_t usage) {

  uint16_t report[1] = { usage };

  usb_hid.sendReport(
    2,
    report,
    sizeof(report)
  );

  delay(5);

  report[0] = 0;

  usb_hid.sendReport(
    2,
    report,
    sizeof(report)
  );
}

// ================= ENCODER ISR =================

void encoderISR() {

  bool clk = digitalRead(ENCODER_CLK);

  if (clk != lastCLK && clk == LOW) {

    if (digitalRead(ENCODER_DT) != clk) {
      encoderDelta--;
    } else {
      encoderDelta++;
    }
  }

  lastCLK = clk;
}

// ================= SETUP =================

void setup() {

  for (int i = 0; i < NUM_BUTTONS; i++) {
    pinMode(buttons[i], INPUT_PULLUP);
  }

  pinMode(ENCODER_CLK, INPUT_PULLUP);
  pinMode(ENCODER_DT, INPUT_PULLUP);
  pinMode(ENCODER_BTN, INPUT_PULLUP);

  lastCLK = digitalRead(ENCODER_CLK);

  usb_hid.setPollInterval(2);

  usb_hid.setReportDescriptor(
    desc_hid_report,
    sizeof(desc_hid_report)
  );

  usb_hid.begin();

  delay(1000);

  attachInterrupt(
    digitalPinToInterrupt(ENCODER_CLK),
    encoderISR,
    CHANGE
  );
}

// ================= LOOP =================

void loop() {

  // -------- BOTÕES --------

  for (int i = 0; i < NUM_BUTTONS; i++) {

    if (digitalRead(buttons[i]) == LOW) {

      sendKey(keys[i]);

      while (digitalRead(buttons[i]) == LOW) {
        delay(1);
      }
    }
  }

  // -------- ENCODER --------

  if (encoderDelta > 0) {

    sendConsumer(HID_USAGE_CONSUMER_VOLUME_INCREMENT);

    encoderDelta = 0;
  }

  if (encoderDelta < 0) {

    sendConsumer(HID_USAGE_CONSUMER_VOLUME_DECREMENT);

    encoderDelta = 0;
  }

  // -------- MUTE --------

  static bool lastButton = HIGH;

  bool currentButton = digitalRead(ENCODER_BTN);

  if (lastButton == HIGH && currentButton == LOW) {

    sendConsumer(HID_USAGE_CONSUMER_MUTE);
  }

  lastButton = currentButton;

  delay(1);
}