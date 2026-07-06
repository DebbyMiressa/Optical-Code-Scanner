#include "decodeQRCode.h"

struct quirc* qr;
struct quirc_code code;
struct quirc_data data;
uint8_t *image;

const int redPin = 5;
const int greenPin = 6;

// Function to initialize the QR code decoder
void initQRCodeDecoder() {
    qr = quirc_new();
    if (qr == NULL) {
        Serial.println("Can't create quirc object");
        return;
    }  
    if (quirc_resize(qr, 320, 240) < 0) {
        Serial.println("Failed to allocate video memory");
        return;
    }

    pinMode(redPin, OUTPUT);
    pinMode(greenPin, OUTPUT);
}

bool buttonPressed() {
  if (digitalRead(BUTTON_PIN) == LOW) { //
    return true;  // optional, this line is never reached
  }
  return false;
}


void initButton() {
  // pinMode(BUTTON_OUT_PIN, OUTPUT);
  // digitalWrite(BUTTON_OUT_PIN, LOW);  // LOW side
  pinMode(BUTTON_PIN, INPUT_PULLUP);  // HIGH by default
}

// Function to decode the QR code from an RGB image
String decodeQRCode(uint16_t* rgb_image) {
    // Initialize the QR code decoder
    int w, h;
    String decodedQRText = "";
    image = quirc_begin(qr, &w, &h);

    // Copy grayscale image (only the green channel)
    for (int n = 0; n < w * h; ++n) {
        uint16_t pix = rgb_image[n];
        image[n] = (pix & 0x7E0) >> 5; // Extract G channel for grayscale
    }
    
    quirc_end(qr);

    // Decode the QR codes found in the image
    int num_codes = quirc_count(qr);
    Serial.println("Number of codes detected: " + String(num_codes));
    if (num_codes == 0) {
      digitalWrite(redPin, HIGH);
      digitalWrite(greenPin, LOW);
    }

    for (int i = 0; i < num_codes; i++) {
        quirc_decode_error_t err;
        quirc_extract(qr, i, &code);
        err = quirc_decode(&code, &data);
        if (err) {
            Serial.printf("DECODE FAILED: %s\n", quirc_strerror(err));
            digitalWrite(redPin, HIGH);
            digitalWrite(greenPin, LOW);
        } else {
            Serial.printf("Data: %s\n", data.payload);
            decodedQRText = String((char*)data.payload);
            digitalWrite(redPin, LOW);
            digitalWrite(greenPin, HIGH);
        }
    }
    delay(1000);
    digitalWrite(redPin, LOW);
    digitalWrite(greenPin, LOW);
    return decodedQRText;
}
