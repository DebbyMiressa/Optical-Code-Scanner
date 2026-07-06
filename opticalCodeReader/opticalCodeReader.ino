#include "sendQRCode.h"

void setup() {
  initBuzzer();
  initQRCodeSender();
  initQRCodeDecoder();
  initJPEGDecoder();
  initCamera();
  initButton();
}

void loop() {
  if (buttonPressed()) {
    if (captureJPEGFrame()) {
      if (decodeJPEG()) {
        String QRText = decodeQRCode(rgb_image);
        if(QRText != ""){
          if(updateQRCharacteristic(QRText)) {
            soundBuzzer();
          }
        }
      } 
    } 
  } else {
      esp_sleep_enable_ext0_wakeup((gpio_num_t)BUTTON_PIN, 0);  // wake on LOW
      esp_deep_sleep_start();
  }
}
