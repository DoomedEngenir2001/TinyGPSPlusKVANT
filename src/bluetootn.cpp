// #include <BLEDevice.h>
// #include <BLEServer.h>
// #include <BLEUtils.h>
// #include <BLE2902.h>
// #include <Arduino.h>
// #include <TinyGPSPlus.h>

// #define SERVICE_UUID "28b99a8e-68b0-43fa-954a-73e3a2bae2fc"
// #define DATA_UUID "a94161b6-c20c-4c10-9338-2831a2d06472"

// void initBLE(BLEServer* server, BLEService* service, BLEAdvertising* adv, BLECharacteristic* gpsData ){
//     BLEDevice::init("GPS TAU 1201");
//     server = BLEDevice::createServer();
//     service = server->createService(SERVICE_UUID);
//     service->start();
//     gpsData = service->createCharacteristic(DATA_UUID, BLECharacteristic::PROPERTY_READ |
//     BLECharacteristic::PROPERTY_WRITE | BLECharacteristic::PROPERTY_NOTIFY);
//     gpsData->addDescriptor(new BLE2902());
//     adv = BLEDevice::getAdvertising();
//     adv->start();
//     Serial.print("BLE inited");
// }
