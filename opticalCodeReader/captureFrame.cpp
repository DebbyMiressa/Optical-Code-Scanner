// captureFrame.cpp
#include "captureFrame.h"
#include <ArduCAM.h>

const int CS = 2; //7
bool is_header = false;
ArduCAM myCAM(OV5642, CS);
uint8_t regVal = myCAM.read_reg(ARDUCHIP_MODE);

static uint8_t* jpegData = nullptr;
static uint32_t jpegDataLength = 0;

void initCamera() {
  uint8_t vid, pid, temp;

  Wire.begin();
  pinMode(CS, OUTPUT);
  digitalWrite(CS, HIGH);
  SPI.begin();
  myCAM.write_reg(0x07, 0x80);
  delay(100);
  myCAM.write_reg(0x07, 0x00);
  delay(100);

  // SPI test
  while (true) {
    myCAM.write_reg(ARDUCHIP_TEST1, 0x55);
    temp = myCAM.read_reg(ARDUCHIP_TEST1);
    if (temp == 0x55) break;
    delay(1000);
  }

  // Detect OV5642
  while (true) {
    myCAM.wrSensorReg16_8(0xff, 0x01);
    myCAM.rdSensorReg16_8(OV5642_CHIPID_HIGH, &vid);
    myCAM.rdSensorReg16_8(OV5642_CHIPID_LOW, &pid);
    if (vid == 0x56 && pid == 0x42) break;
    delay(1000);
  }

  myCAM.set_format(JPEG);
  myCAM.InitCAM();
  myCAM.write_reg(ARDUCHIP_TIM, VSYNC_LEVEL_MASK);
  myCAM.OV5642_set_JPEG_size(OV5642_320x240);
  delay(1000);
  myCAM.write_reg(ARDUCHIP_MODE, regVal | FIFO_PWRDN_MASK); // Set power-down bit
}

bool captureJPEGFrame() {

  myCAM.flush_fifo();
  myCAM.clear_fifo_flag();
  myCAM.start_capture();
  delay(20);

  if (!myCAM.get_bit(ARDUCHIP_TRIG, CAP_DONE_MASK)) return false;

  uint32_t length = myCAM.read_fifo_length();
  if (length == 0 || length >= MAX_FIFO_SIZE) return false;

  if (jpegData != nullptr) {
    free(jpegData);
  }

  jpegData = (uint8_t*) malloc(length);
  if (!jpegData) return false;

  jpegDataLength = 0;

  myCAM.CS_LOW();
  myCAM.set_fifo_burst();

  uint8_t temp = SPI.transfer(0x00);
  uint8_t temp_last;
  length--;

  while (length--) {
    temp_last = temp;
    temp = SPI.transfer(0x00);

    if (is_header) {
      jpegData[jpegDataLength++] = temp;
    } else if (temp_last == 0xFF && temp == 0xD8) {
      is_header = true;
      jpegData[jpegDataLength++] = temp_last;
      jpegData[jpegDataLength++] = temp;
    }

    if (temp_last == 0xFF && temp == 0xD9) break;
    delayMicroseconds(15);
  }

  myCAM.CS_HIGH();
  is_header = false;

  return true;
}

const uint8_t* getJPEGData() {
  return jpegData;
}

uint32_t getJPEGDataLength() {
  return jpegDataLength;
}
