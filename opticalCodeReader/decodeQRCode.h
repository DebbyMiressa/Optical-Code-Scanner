#ifndef DECODE_QR_CODE_H
#define DECODE_QR_CODE_H

#define BUTTON_PIN 4
// #define BUTTON_OUT_PIN 10
// #define BUTTON_IN_PIN 11

#include "quirc.h"
#include "decodeJPEG.h" // Include captureFrame for access to image dimensions (IMG_WIDTH, IMG_HEIGHT)

// Function to initialize the QR code decoder
void initQRCodeDecoder();
void initButton();

// Function to decode a QR code from an RGB image
String decodeQRCode(uint16_t* rgb_image);

// Function to check if SPDT Momentary Pushbutton is pressed or not
bool buttonPressed();

#endif // DECODE_QR_CODE_H
