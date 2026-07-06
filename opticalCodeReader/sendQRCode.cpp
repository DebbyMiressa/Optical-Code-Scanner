#include "sendQRCode.h"

BLEServer* pServer = nullptr;
BLECharacteristic* pQRCharacteristic = nullptr;

#define SERVICE_UUID        "6e400001-b5a3-f393-e0a9-e50e24dcca9e"
#define CHARACTERISTIC_UUID "6e400003-b5a3-f393-e0a9-e50e24dcca9e"

void initQRCodeSender() {
  BLEDevice::init("ESP32_QR_Scanner");

  pServer = BLEDevice::createServer();
  BLEService* pService = pServer->createService(SERVICE_UUID);

  pQRCharacteristic = pService->createCharacteristic(
    CHARACTERISTIC_UUID,
    BLECharacteristic::PROPERTY_READ |
    BLECharacteristic::PROPERTY_NOTIFY
  );

  pQRCharacteristic->addDescriptor(new BLE2902());

  pQRCharacteristic->setValue("Waiting for QR...");

  pService->start();
  BLEAdvertising* pAdvertising = BLEDevice::getAdvertising();
  pAdvertising->addServiceUUID(SERVICE_UUID);
  pAdvertising->start();

  Serial.println("BLE QR Code Sender is ready.");
}

bool updateQRCharacteristic(String qrText) {
  if (pQRCharacteristic) {
    pQRCharacteristic->setValue(qrText.c_str());
    pQRCharacteristic->notify();
    Serial.println("Sent via BLE: " + qrText);
  }
  return pQRCharacteristic;
}

void initBuzzer() {
  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);
}

void soundBuzzer() {
  tone(BUZZER_PIN, 4000, 200);
}
