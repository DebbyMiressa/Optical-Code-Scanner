#ifndef CAPTURE_FRAME_H
#define CAPTURE_FRAME_H

#include <Arduino.h>
#include <Wire.h>
#include <SPI.h>

void initCamera();
bool captureJPEGFrame();
const uint8_t* getJPEGData();   // Returns pointer to the byte array
uint32_t getJPEGDataLength();    // Returns length of that array

#endif
