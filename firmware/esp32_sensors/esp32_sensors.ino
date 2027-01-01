// ESP32 Sensors
//
// Reads a DHT11 (temperature, humidity), a light sensor module (digital output)
// and an HC-SR501 PIR motion sensor, and publishes the values over BLE as one
// notifying characteristic. A status LED shows the connection state.
//
// Protocol: see docs/protocol.md

#include <BLEDevice.h>
#include <BLEServer.h>
#include <BLEUtils.h>
#include <BLE2902.h>
#include <DHT.h>

const int DHT_PIN = 27;
const int LIGHT_PIN = 34;
const int MOTION_PIN = 32;
const int LED_PIN = 4;

const unsigned long BLINK_MS = 400;        
const unsigned long DHT_INTERVAL_MS = 2000; 
const int DARK_LEVEL = HIGH;             

#define DEVICE_NAME  "ESP32-Sensors"
#define SERVICE_UUID "a1b2c3d4-0001-4000-8000-00805f9b34fb"
#define STATE_UUID   "a1b2c3d4-0002-4000-8000-00805f9b34fb"

DHT dht(DHT_PIN, DHT11);
BLECharacteristic* stateChar;
bool deviceConnected = false;
float temperature = NAN;
float humidity = NAN;
unsigned long lastDhtRead = 0;
String lastState = "";

class ServerCallbacks : public BLEServerCallbacks {
  void onConnect(BLEServer*) { deviceConnected = true; }
  void onDisconnect(BLEServer*) {
    deviceConnected = false;
    BLEDevice::startAdvertising();
  }
};

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  pinMode(LIGHT_PIN, INPUT);
  pinMode(MOTION_PIN, INPUT);
  dht.begin();

  BLEDevice::init(DEVICE_NAME);
  BLEServer* server = BLEDevice::createServer();
  server->setCallbacks(new ServerCallbacks());

  BLEService* service = server->createService(SERVICE_UUID);
  stateChar = service->createCharacteristic(
      STATE_UUID,
      BLECharacteristic::PROPERTY_READ | BLECharacteristic::PROPERTY_NOTIFY);
  stateChar->addDescriptor(new BLE2902());
  service->start();

  BLEAdvertising* adv = BLEDevice::getAdvertising();
  adv->addServiceUUID(SERVICE_UUID);
  adv->setScanResponse(true);
  BLEDevice::startAdvertising();
  Serial.println("BLE ready: " DEVICE_NAME);
}

void loop() {
  if (deviceConnected) {
    digitalWrite(LED_PIN, HIGH);
  } else {
    digitalWrite(LED_PIN, (millis() / BLINK_MS) % 2);
  }

  if (millis() - lastDhtRead >= DHT_INTERVAL_MS) {
    lastDhtRead = millis();
    float h = dht.readHumidity();
    float t = dht.readTemperature();
    if (!isnan(h) && !isnan(t)) {
      humidity = h;
      temperature = t;
    }
  }

  bool dark = digitalRead(LIGHT_PIN) == DARK_LEVEL;
  bool motion = digitalRead(MOTION_PIN) == HIGH;

  String state =
      (isnan(temperature) ? String("--") : String((int)round(temperature))) + "," +
      (isnan(humidity) ? String("--") : String((int)round(humidity))) + "," +
      String(dark ? 1 : 0) + "," + String(motion ? 1 : 0);

  if (state != lastState) {
    lastState = state;
    stateChar->setValue(state.c_str());
    if (deviceConnected) stateChar->notify();
    Serial.println(state);
  }
  delay(20);
}
