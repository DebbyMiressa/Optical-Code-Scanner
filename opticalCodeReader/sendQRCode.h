#ifndef SEND_QR_CODE_H
#define SEND_QR_CODE_H

#define BUZZER_PIN 3 //8

#include "decodeQRCode.h" // Include decodedQRText
#include <BLEDevice.h>
#include <BLEServer.h>
#include <BLEUtils.h>
#include <BLE2902.h>

// Function to initialize the QR text sender
void initQRCodeSender();    // Init BLE
void initBuzzer();

// Make 1kHz short duration buzz
void soundBuzzer();

// Push QR code via BLE
bool updateQRCharacteristic(String);

#endif // SEND_QR_CODE_H
