#ifndef DECODE_JPEG_H
#define DECODE_JPEG_H

#include <TJpg_Decoder.h>
#include "captureFrame.h"     // Include data (getJPEGData(), getJPEGDataLength())

extern uint16_t *rgb_image;   // Pointer to the RGB image buffer
extern uint16_t IMG_WIDTH;
extern uint16_t IMG_HEIGHT;

bool rgb_output(int16_t x, int16_t y, uint16_t w, uint16_t h, uint16_t *bitmap);
void initJPEGDecoder(); // Initializes the JPEG decoder and sets the callback
bool decodeJPEG();       // Decodes JPEG data from getJPEGData and fills rgb_image[]

#endif // DECODE_JPEG_H
