#include "decodeJPEG.h"

uint16_t IMG_WIDTH = 0, IMG_HEIGHT = 0;
uint16_t *rgb_image;

bool rgb_output(int16_t x, int16_t y, uint16_t w, uint16_t h, uint16_t *bitmap) {
    const uint8_t threshold = 128;

    for (int row = 0; row < h; row++) {
        for (int col = 0; col < w; col++) {
            uint32_t dest_x = x + col;
            uint32_t dest_y = y + row;

            if (dest_x >= IMG_WIDTH || dest_y >= IMG_HEIGHT)
                continue;

            // Retrieve the RGB565 color from the bitmap
            uint16_t color = bitmap[row * w + col];

            // Store the RGB565 value directly
            int idx = (dest_y * IMG_WIDTH + dest_x);
            rgb_image[idx] = color;
        }
    }

    return true;
}

void initJPEGDecoder() {
  TJpgDec.setJpgScale(1);
  TJpgDec.setSwapBytes(false);
  TJpgDec.setCallback(rgb_output); // Set the callback correctly
}

bool decodeJPEG() {
  const uint8_t * jpegData = getJPEGData(); // Call the getter with no args
  uint32_t jpegLength = getJPEGDataLength(); // Get the JPEG length
    
  if (!jpegData || jpegLength == 0) {
    Serial.println("No JPEG data available.");
    return false;
  }

  // Get the size of the JPEG image
  TJpgDec.getJpgSize(&IMG_WIDTH, &IMG_HEIGHT, jpegData, jpegLength);

  // Free previously allocated image buffer
  if (rgb_image) {
    free(rgb_image);
    rgb_image = nullptr;
  }
    
  // Allocate new buffer for the RGB image
  rgb_image = (uint16_t *)ps_malloc(IMG_WIDTH * IMG_HEIGHT * sizeof(uint16_t));
  if (!rgb_image) {
    Serial.println("Failed to allocate rgb_image.");
    return false;
  }

  // Decode and draw the JPEG image
  TJpgDec.drawJpg(0, 0, jpegData, jpegLength);

  return true;
}
