
#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include <Update.h>
#include <Preferences.h>
#include <math.h>
#include <stdlib.h>
#include "WebPages.h"

// Wi-Fi
const char* WIFI_SSID = "";
const char* WIFI_PASSWORD = "";

// Авторизация веб-панели
const char* WEB_USER = "";
const char* WEB_PASSWORD = "";

// Настройки
#define MOSFET_PIN 10

// Измерительные входы ESP32-C3 (ADC1).
constexpr uint8_t BATTERY_ADC_PIN = 0;
constexpr uint8_t BUS_ADC_PIN = 1;
constexpr uint8_t CHARGER_ADC_PIN = 3;
uint8_t rgbRedPin = 4;
uint8_t rgbGreenPin = 6;
uint8_t rgbBluePin = 7;
constexpr uint8_t RGB_PIN_CANDIDATES[] = {4, 5, 6, 7};

// Интервалы и число выборок можно менять независимо.
constexpr uint32_t BATTERY_POLL_INTERVAL_MS = 1000;
constexpr uint32_t BUS_POLL_INTERVAL_MS = 1000;
constexpr uint32_t CHARGER_POLL_INTERVAL_MS = 100;
constexpr uint8_t ADC_SAMPLES_PER_READING = 8;

// Напряжение линии = напряжение на ADC × коэффициент.
// NAN означает, что коэффициент пока не настроен.
float batteryVoltageFactor = NAN;
float busVoltageFactor = NAN;
float chargerVoltageFactor = NAN;
float chargerPresentThresholdV = NAN;

struct VoltageReading {
  uint32_t adcMillivolts = 0;
  bool valid = false;
  bool sampled = false;
  uint32_t measuredAtMs = 0;
};

VoltageReading batteryReading;
VoltageReading busReading;
VoltageReading chargerReading;

uint32_t lastBatteryPollMs = 0;
uint32_t lastBusPollMs = 0;
uint32_t lastChargerPollMs = 0;
Preferences preferences;
bool otaInProgress = false;
constexpr char FIRMWARE_VERSION[] = "dev";

enum DeviceStatus : uint8_t {
  STATUS_INITIALIZING,
  STATUS_MONITORING_ONLY,
  STATUS_WARNING,
  STATUS_ERROR,
  STATUS_WIFI_DISCONNECTED,
  STATUS_OTA_UPDATE
};

uint32_t rgbInitializing = 0x4A8CFF;
uint32_t rgbMonitoring = 0x38D9C2;
uint32_t rgbWarning = 0xF1BB65;
uint32_t rgbError = 0xFF5E6C;
uint32_t rgbWifiDisconnected = 0xA783FF;
uint32_t rgbOtaUpdate = 0x68B5FF;
bool rgbCommonAnode = true;
DeviceStatus activeDeviceStatus = STATUS_INITIALIZING;

WebServer server(80);

bool checkAuth() {
  if (server.authenticate(WEB_USER, WEB_PASSWORD)) {
    return true;
  }

  server.requestAuthentication();
  return false;
}

bool parsePositiveFactor(const String& text, float& factor) {
  if (text.length() == 0) {
    factor = NAN;
    return true;
  }

  char* end = nullptr;
  const float parsed = strtof(text.c_str(), &end);
  if (end == text.c_str() || *end != '\0' || !isfinite(parsed) ||
      parsed <= 0.0f || parsed > 1000000.0f) {
    return false;
  }

  factor = parsed;
  return true;
}

void loadVoltageFactors() {
  preferences.begin("ups", true);
  batteryVoltageFactor = preferences.getFloat("factor0", NAN);
  busVoltageFactor = preferences.getFloat("factor1", NAN);
  chargerVoltageFactor = preferences.getFloat("factor3", NAN);
  chargerPresentThresholdV = preferences.getFloat("chargerThreshold", NAN);
  preferences.end();

  if (!isfinite(batteryVoltageFactor) || batteryVoltageFactor <= 0.0f) {
    batteryVoltageFactor = NAN;
  }
  if (!isfinite(busVoltageFactor) || busVoltageFactor <= 0.0f) {
    busVoltageFactor = NAN;
  }
  if (!isfinite(chargerVoltageFactor) || chargerVoltageFactor <= 0.0f) {
    chargerVoltageFactor = NAN;
  }
  if (!isfinite(chargerPresentThresholdV) || chargerPresentThresholdV <= 0.0f) {
    chargerPresentThresholdV = NAN;
  }
}

void saveVoltageFactors(float batteryFactor, float busFactor,
                        float chargerFactor) {
  preferences.begin("ups", false);
  if (isfinite(batteryFactor)) preferences.putFloat("factor0", batteryFactor);
  else preferences.remove("factor0");
  if (isfinite(busFactor)) preferences.putFloat("factor1", busFactor);
  else preferences.remove("factor1");
  if (isfinite(chargerFactor)) preferences.putFloat("factor3", chargerFactor);
  else preferences.remove("factor3");
  preferences.end();

  batteryVoltageFactor = batteryFactor;
  busVoltageFactor = busFactor;
  chargerVoltageFactor = chargerFactor;
}

void loadRgbColors() {
  preferences.begin("ups", true);
  rgbInitializing = preferences.getUInt("rgbInit", rgbInitializing);
  rgbMonitoring = preferences.getUInt("rgbMonitor", rgbMonitoring);
  rgbWarning = preferences.getUInt("rgbWarning", rgbWarning);
  rgbError = preferences.getUInt("rgbError", rgbError);
  rgbWifiDisconnected = preferences.getUInt("rgbWifiLost", rgbWifiDisconnected);
  rgbOtaUpdate = preferences.getUInt("rgbOta", rgbOtaUpdate);
  rgbCommonAnode = preferences.getBool("rgbAnode", true);
  rgbRedPin = preferences.getUChar("rgbPinR", 4);
  rgbGreenPin = preferences.getUChar("rgbPinG", 6);
  rgbBluePin = preferences.getUChar("rgbPinB", 7);
  preferences.end();

  const bool pinsAllowed =
      (rgbRedPin == 4 || rgbRedPin == 5 || rgbRedPin == 6 || rgbRedPin == 7) &&
      (rgbGreenPin == 4 || rgbGreenPin == 5 || rgbGreenPin == 6 || rgbGreenPin == 7) &&
      (rgbBluePin == 4 || rgbBluePin == 5 || rgbBluePin == 6 || rgbBluePin == 7) &&
      rgbRedPin != rgbGreenPin && rgbRedPin != rgbBluePin &&
      rgbGreenPin != rgbBluePin;
  if (!pinsAllowed) {
    rgbRedPin = 4;
    rgbGreenPin = 6;
    rgbBluePin = 7;
  }
}

String jsonQuoted(const String& value);

bool parseRgbColor(const String& text, uint32_t& color) {
  if (text.length() != 7 || text[0] != '#') return false;
  uint32_t parsed = 0;
  for (uint8_t i = 1; i < 7; ++i) {
    const char ch = text[i];
    uint8_t digit;
    if (ch >= '0' && ch <= '9') digit = ch - '0';
    else if (ch >= 'a' && ch <= 'f') digit = ch - 'a' + 10;
    else if (ch >= 'A' && ch <= 'F') digit = ch - 'A' + 10;
    else return false;
    parsed = (parsed << 4) | digit;
  }
  color = parsed;
  return true;
}

bool isAllowedRgbPin(uint8_t pin) {
  for (uint8_t candidate : RGB_PIN_CANDIDATES) {
    if (candidate == pin) return true;
  }
  return false;
}

bool parseRgbPin(const String& text, uint8_t& pin) {
  if (text.length() == 0) return false;
  char* end = nullptr;
  const long parsed = strtol(text.c_str(), &end, 10);
  if (end == text.c_str() || *end != '\0' || parsed < 0 || parsed > 255 ||
      !isAllowedRgbPin(static_cast<uint8_t>(parsed))) {
    return false;
  }
  pin = static_cast<uint8_t>(parsed);
  return true;
}

String rgbColorJson(uint32_t color) {
  char value[8];
  snprintf(value, sizeof(value), "#%06lX",
           static_cast<unsigned long>(color & 0xFFFFFF));
  return jsonQuoted(String(value));
}

uint32_t rgbColorForStatus(DeviceStatus status) {
  switch (status) {
    case STATUS_INITIALIZING: return rgbInitializing;
    case STATUS_MONITORING_ONLY: return rgbMonitoring;
    case STATUS_WARNING: return rgbWarning;
    case STATUS_ERROR: return rgbError;
    case STATUS_WIFI_DISCONNECTED: return rgbWifiDisconnected;
    case STATUS_OTA_UPDATE: return rgbOtaUpdate;
  }
  return rgbError;
}

const char* deviceStatusName(DeviceStatus status) {
  switch (status) {
    case STATUS_INITIALIZING: return "INITIALIZING";
    case STATUS_MONITORING_ONLY: return "MONITORING_ONLY";
    case STATUS_WARNING: return "WARNING";
    case STATUS_ERROR: return "ERROR";
    case STATUS_WIFI_DISCONNECTED: return "WIFI_DISCONNECTED";
    case STATUS_OTA_UPDATE: return "OTA_UPDATE";
  }
  return "ERROR";
}

void applyRgbColor(uint32_t color) {
  const uint8_t red = (color >> 16) & 0xFF;
  const uint8_t green = (color >> 8) & 0xFF;
  const uint8_t blue = color & 0xFF;
  // Common-anode channels are active-low; common-cathode channels are active-high.
  analogWrite(rgbRedPin, rgbCommonAnode ? 255 - red : red);
  analogWrite(rgbGreenPin, rgbCommonAnode ? 255 - green : green);
  analogWrite(rgbBluePin, rgbCommonAnode ? 255 - blue : blue);
}

void configureRgbLed() {
  pinMode(rgbRedPin, OUTPUT);
  pinMode(rgbGreenPin, OUTPUT);
  pinMode(rgbBluePin, OUTPUT);
  const uint8_t offLevel = rgbCommonAnode ? HIGH : LOW;
  digitalWrite(rgbRedPin, offLevel);
  digitalWrite(rgbGreenPin, offLevel);
  digitalWrite(rgbBluePin, offLevel);
  applyRgbColor(rgbColorForStatus(activeDeviceStatus));
}

DeviceStatus calculateDeviceStatus(uint32_t nowMs) {
  if (otaInProgress) return STATUS_OTA_UPDATE;
  if (WiFi.status() != WL_CONNECTED) return STATUS_WIFI_DISCONNECTED;

  const VoltageReading* readings[] = {
    &batteryReading, &busReading, &chargerReading
  };
  for (const VoltageReading* reading : readings) {
    if (reading->sampled && (!reading->valid ||
        nowMs - reading->measuredAtMs > 5000)) {
      return STATUS_ERROR;
    }
  }

  if (!batteryReading.sampled || !busReading.sampled ||
      !chargerReading.sampled) {
    return STATUS_INITIALIZING;
  }

  const bool allFactorsSet = isfinite(batteryVoltageFactor) &&
      isfinite(busVoltageFactor) && isfinite(chargerVoltageFactor);
  return allFactorsSet ? STATUS_MONITORING_ONLY : STATUS_WARNING;
}

void updateRgbStatus(uint32_t nowMs) {
  const DeviceStatus newStatus = calculateDeviceStatus(nowMs);
  if (newStatus != activeDeviceStatus) {
    activeDeviceStatus = newStatus;
    applyRgbColor(rgbColorForStatus(activeDeviceStatus));
  }
}

void saveRgbColors(uint32_t initializing, uint32_t monitoring,
                   uint32_t warning, uint32_t error,
                   uint32_t wifiDisconnected, uint32_t otaUpdate,
                   bool commonAnode, uint8_t redPin,
                   uint8_t greenPin, uint8_t bluePin) {
  const uint8_t oldRedPin = rgbRedPin;
  const uint8_t oldGreenPin = rgbGreenPin;
  const uint8_t oldBluePin = rgbBluePin;
  applyRgbColor(0);
  pinMode(oldRedPin, INPUT);
  pinMode(oldGreenPin, INPUT);
  pinMode(oldBluePin, INPUT);

  rgbRedPin = redPin;
  rgbGreenPin = greenPin;
  rgbBluePin = bluePin;
  rgbCommonAnode = commonAnode;
  pinMode(rgbRedPin, OUTPUT);
  pinMode(rgbGreenPin, OUTPUT);
  pinMode(rgbBluePin, OUTPUT);
  const uint8_t offLevel = rgbCommonAnode ? HIGH : LOW;
  digitalWrite(rgbRedPin, offLevel);
  digitalWrite(rgbGreenPin, offLevel);
  digitalWrite(rgbBluePin, offLevel);

  preferences.begin("ups", false);
  preferences.putUInt("rgbInit", initializing);
  preferences.putUInt("rgbMonitor", monitoring);
  preferences.putUInt("rgbWarning", warning);
  preferences.putUInt("rgbError", error);
  preferences.putUInt("rgbWifiLost", wifiDisconnected);
  preferences.putUInt("rgbOta", otaUpdate);
  preferences.putBool("rgbAnode", commonAnode);
  preferences.putUChar("rgbPinR", redPin);
  preferences.putUChar("rgbPinG", greenPin);
  preferences.putUChar("rgbPinB", bluePin);
  preferences.end();

  rgbInitializing = initializing;
  rgbMonitoring = monitoring;
  rgbWarning = warning;
  rgbError = error;
  rgbWifiDisconnected = wifiDisconnected;
  rgbOtaUpdate = otaUpdate;
  applyRgbColor(rgbColorForStatus(activeDeviceStatus));
}

bool readAveragedAdcMillivolts(uint8_t pin, uint32_t& averageMillivolts) {
  uint64_t sum = 0;
  for (uint8_t sample = 0; sample < ADC_SAMPLES_PER_READING; ++sample) {
    sum += analogReadMilliVolts(pin);
  }

  averageMillivolts = sum / ADC_SAMPLES_PER_READING;
  // Верхняя граница измерения ADC ESP32-C3 при ослаблении 11 dB.
  return averageMillivolts <= 2500;
}

void updateVoltageReading(uint8_t pin, VoltageReading& reading,
                          uint32_t nowMs) {
  reading.valid = readAveragedAdcMillivolts(pin, reading.adcMillivolts);
  reading.sampled = true;
  reading.measuredAtMs = nowMs;

  Serial.printf("GPIO%u ADC: ", pin);
  if (!reading.valid) {
    Serial.printf("OUT_OF_RANGE (%lu mV)\n",
                  static_cast<unsigned long>(reading.adcMillivolts));
    return;
  }

  Serial.printf("%lu mV", static_cast<unsigned long>(reading.adcMillivolts));
  float factor = NAN;
  if (pin == BATTERY_ADC_PIN) factor = batteryVoltageFactor;
  else if (pin == BUS_ADC_PIN) factor = busVoltageFactor;
  else if (pin == CHARGER_ADC_PIN) factor = chargerVoltageFactor;

  if (isfinite(factor) && factor > 0.0f) {
    const float lineVoltage = reading.adcMillivolts * factor / 1000.0f;
    Serial.printf("; line_estimate: %.3f V\n", lineVoltage);
  } else {
    Serial.println("; line_estimate: NOT_CONFIGURED");
  }
}

void configureVoltageInputs() {
  analogReadResolution(12);
  analogSetPinAttenuation(BATTERY_ADC_PIN, ADC_11db);
  analogSetPinAttenuation(BUS_ADC_PIN, ADC_11db);
  analogSetPinAttenuation(CHARGER_ADC_PIN, ADC_11db);
  pinMode(BATTERY_ADC_PIN, INPUT);
  pinMode(BUS_ADC_PIN, INPUT);
  pinMode(CHARGER_ADC_PIN, INPUT);
}

void pollVoltageInputs(uint32_t nowMs) {
  if (nowMs - lastChargerPollMs >= CHARGER_POLL_INTERVAL_MS) {
    lastChargerPollMs = nowMs;
    updateVoltageReading(CHARGER_ADC_PIN, chargerReading, nowMs);
  }
  if (nowMs - lastBatteryPollMs >= BATTERY_POLL_INTERVAL_MS) {
    lastBatteryPollMs = nowMs;
    updateVoltageReading(BATTERY_ADC_PIN, batteryReading, nowMs);
  }
  if (nowMs - lastBusPollMs >= BUS_POLL_INTERVAL_MS) {
    lastBusPollMs = nowMs;
    updateVoltageReading(BUS_ADC_PIN, busReading, nowMs);
  }
}

String factorJson(float factor) {
  return isfinite(factor) && factor > 0.0f ? String(factor, 6) : "null";
}

String jsonQuoted(const String& value) {
  String escaped;
  escaped.reserve(value.length() + 8);
  escaped += '"';
  for (size_t i = 0; i < value.length(); ++i) {
    const uint8_t ch = static_cast<uint8_t>(value[i]);
    if (ch == '"' || ch == '\\') {
      escaped += '\\';
      escaped += static_cast<char>(ch);
    } else if (ch == '\n') {
      escaped += "\\n";
    } else if (ch == '\r') {
      escaped += "\\r";
    } else if (ch == '\t') {
      escaped += "\\t";
    } else if (ch < 0x20) {
      escaped += ' ';
    } else {
      escaped += static_cast<char>(ch);
    }
  }
  escaped += '"';
  return escaped;
}

void appendMeasurementJson(String& json, const VoltageReading& reading,
                           float factor, uint32_t nowMs) {
  const bool hasSample = reading.sampled;
  const uint32_t ageMs = hasSample ? nowMs - reading.measuredAtMs : 0;
  const bool fresh = hasSample && ageMs <= 5000;
  const bool adcValid = fresh && reading.valid;
  const bool factorSet = isfinite(factor) && factor > 0.0f;
  const bool estimateAvailable = adcValid && factorSet;
  float estimate = NAN;
  if (estimateAvailable) {
    estimate = (reading.adcMillivolts / 1000.0f) * factor;
  }

  const char* status = "UNAVAILABLE";
  if (hasSample && fresh && !reading.valid) status = "SENSOR_ERROR";
  else if (adcValid && !factorSet) status = "COEFFICIENT_NOT_SET";
  else if (estimateAvailable) status = "UNCALIBRATED_ESTIMATE";

  json += "{\"adcMillivolts\":";
  json += hasSample ? String(reading.adcMillivolts) : "null";
  json += ",\"factor\":";
  json += factorJson(factor);
  json += ",\"voltageV\":null,\"estimatedVoltageV\":";
  json += estimateAvailable && isfinite(estimate) ? String(estimate, 4) : "null";
  json += ",\"available\":";
  json += estimateAvailable && isfinite(estimate) ? "true" : "false";
  json += ",\"calibrated\":false,\"status\":";
  json += jsonQuoted(status);
  json += ",\"ageMs\":";
  json += hasSample ? String(ageMs) : "null";
  json += "}";
}

bool getVoltageEstimate(const VoltageReading& reading, float factor,
                        uint32_t nowMs, float& voltage) {
  if (!reading.sampled || !reading.valid ||
      nowMs - reading.measuredAtMs > 5000 ||
      !isfinite(factor) || factor <= 0.0f) {
    return false;
  }
  voltage = (reading.adcMillivolts / 1000.0f) * factor;
  return isfinite(voltage);
}

String makeApiStatus() {
  const uint32_t nowMs = millis();
  updateRgbStatus(nowMs);
  const bool wifiConnected = WiFi.status() == WL_CONNECTED;
  const String ip = wifiConnected ? WiFi.localIP().toString() : String();
  const String ssid = wifiConnected ? WiFi.SSID() : String();
  const int rssi = wifiConnected ? WiFi.RSSI() : 0;
  const bool mosfetCommandHigh = digitalRead(MOSFET_PIN) == HIGH;
  float chargerVoltageEstimate = NAN;
  float batteryVoltageEstimate = NAN;
  float busVoltageEstimate = NAN;
  const bool chargerEstimateAvailable = getVoltageEstimate(
      chargerReading, chargerVoltageFactor, nowMs, chargerVoltageEstimate);
  const bool batteryEstimateAvailable = getVoltageEstimate(
      batteryReading, batteryVoltageFactor, nowMs, batteryVoltageEstimate);
  const bool busEstimateAvailable = getVoltageEstimate(
      busReading, busVoltageFactor, nowMs, busVoltageEstimate);
  const bool chargerThresholdSet = isfinite(chargerPresentThresholdV) &&
                                   chargerPresentThresholdV > 0.0f;
  const char* chargerPowerStatus = "UNKNOWN";
  if (chargerThresholdSet && chargerEstimateAvailable) {
    chargerPowerStatus = chargerVoltageEstimate <= chargerPresentThresholdV
        ? "NO_POWER" : "AVAILABLE_ESTIMATE";
  }
  const bool batterySupplyEstimate =
      strcmp(chargerPowerStatus, "NO_POWER") == 0 &&
      batteryEstimateAvailable && busEstimateAvailable;
  const bool chargerSupplyEstimate =
      strcmp(chargerPowerStatus, "AVAILABLE_ESTIMATE") == 0 &&
      busEstimateAvailable;
  const bool chargerPathEstimate =
      strcmp(chargerPowerStatus, "AVAILABLE_ESTIMATE") == 0 &&
      mosfetCommandHigh;
  String json;
  json.reserve(1050);
  json += "{\"system\":{";
  json += "\"state\":";
  json += jsonQuoted(deviceStatusName(activeDeviceStatus));
  json += ",\"stateHint\":";
  const char* stateHint = "Charge mode and energy direction are not measured.";
  if (activeDeviceStatus == STATUS_WARNING) stateHint = "Divider factors are not configured.";
  else if (activeDeviceStatus == STATUS_ERROR) stateHint = "An ADC channel is out of range or stale.";
  else if (activeDeviceStatus == STATUS_WIFI_DISCONNECTED) stateHint = "Wi-Fi is disconnected.";
  else if (activeDeviceStatus == STATUS_OTA_UPDATE) stateHint = "Firmware update is in progress.";
  else if (activeDeviceStatus == STATUS_INITIALIZING) stateHint = "Waiting for first ADC samples.";
  json += jsonQuoted(stateHint);
  json += ",";
  json += "\"uptimeMs\":" + String(nowMs) + ",";
  json += "\"freeHeapBytes\":" + String(ESP.getFreeHeap()) + ",";
  json += "\"firmwareVersion\":" + jsonQuoted(FIRMWARE_VERSION) + ",";
  json += "\"webServer\":\"RUNNING\",\"otaInProgress\":";
  json += otaInProgress ? "true" : "false";
  json += "},\"rgbLed\":{";
  json += "\"enabled\":true,\"commonAnode\":";
  json += rgbCommonAnode ? "true," : "false,";
  json += "\"pins\":{\"red\":" + String(rgbRedPin) + ",\"green\":" +
          String(rgbGreenPin) + ",\"blue\":" + String(rgbBluePin) +
          "},\"availablePins\":[4,5,6,7],";
  json += "\"status\":" + jsonQuoted(deviceStatusName(activeDeviceStatus)) + ",";
  json += "\"activeColor\":" + rgbColorJson(rgbColorForStatus(activeDeviceStatus)) + ",";
  json += "\"colors\":{";
  json += "\"initializing\":" + rgbColorJson(rgbInitializing) + ",";
  json += "\"monitoring\":" + rgbColorJson(rgbMonitoring) + ",";
  json += "\"warning\":" + rgbColorJson(rgbWarning) + ",";
  json += "\"error\":" + rgbColorJson(rgbError) + ",";
  json += "\"wifiDisconnected\":" + rgbColorJson(rgbWifiDisconnected) + ",";
  json += "\"otaUpdate\":" + rgbColorJson(rgbOtaUpdate) + "}},\"wifi\":{";
  json += "\"connected\":";
  json += wifiConnected ? "true" : "false";
  json += ",\"ssid\":" + (wifiConnected ? jsonQuoted(ssid) : String("null"));
  json += ",\"ip\":" + (wifiConnected ? jsonQuoted(ip) : String("null"));
  json += ",\"rssi\":";
  json += wifiConnected ? String(rssi) : String("null");
  json += "},\"measurements\":{";
  json += "\"battery\":";
  appendMeasurementJson(json, batteryReading, batteryVoltageFactor, nowMs);
  json += ",\"bus\":";
  appendMeasurementJson(json, busReading, busVoltageFactor, nowMs);
  json += ",\"charger\":";
  appendMeasurementJson(json, chargerReading, chargerVoltageFactor, nowMs);
  json += "},\"charging\":{";
  json += "\"gpio10\":{\"pin\":10,\"commandHigh\":";
  json += mosfetCommandHigh ? "true" : "false";
  json += ",\"state\":";
  json += jsonQuoted(mosfetCommandHigh ? "ON" : "OFF");
  json += ",\"logic\":";
  json += jsonQuoted(mosfetCommandHigh ? "HIGH" : "LOW");
  json += ",\"mode\":\"MANUAL\",\"physicalFeedback\":false},";
  json += "\"chargerPower\":" + jsonQuoted(chargerPowerStatus) + ",";
  json += "\"chargerPresentThresholdV\":";
  json += chargerThresholdSet ? String(chargerPresentThresholdV, 3) : String("null");
  json += ",\"restorationCharge\":\"NOT_IMPLEMENTED\"},";
  json += "\"powerFlow\":{";
  json += "\"chargerToBattery\":";
  const char* chargeFlowStatus = chargerPathEstimate ? "ESTIMATED_ENABLED" :
      (strcmp(chargerPowerStatus, "NO_POWER") == 0 ? "NO_POWER" : "UNKNOWN");
  json += jsonQuoted(chargeFlowStatus);
  json += ",\"batteryToBus\":";
  json += jsonQuoted(batterySupplyEstimate ? "ESTIMATED" : "UNKNOWN");
  json += ",\"chargerToBus\":";
  json += jsonQuoted(chargerSupplyEstimate ? "ESTIMATED" : "UNKNOWN");
  json += ",\"busToLoad\":";
  json += jsonQuoted((batterySupplyEstimate || chargerSupplyEstimate)
                         ? "ESTIMATED" : "UNKNOWN");
  json += ",\"directionIllustrative\":true}}";
  return json;
}

void setup() {
  // Безопасное состояние MOSFET
  digitalWrite(MOSFET_PIN, LOW);
  pinMode(MOSFET_PIN, OUTPUT);

  Serial.begin(115200);
  delay(500);

  Serial.println("\nUPS Web starting");

  configureVoltageInputs();
  loadVoltageFactors();
  loadRgbColors();
  configureRgbLed();

  WiFi.mode(WIFI_STA);
  WiFi.setHostname("ups-esp32");
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  Serial.print("Connecting to Wi-Fi");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
    updateRgbStatus(millis());
  }
  updateRgbStatus(millis());

  Serial.println();
  Serial.print("IP: ");
  Serial.println(WiFi.localIP());

  // Главная страница
  server.on("/", HTTP_GET, []() {
    if (!checkAuth()) return;
    server.send_P(200, "text/html", MAIN_HTML);
  });

  server.on("/settings", HTTP_GET, []() {
    if (!checkAuth()) return;
    server.send_P(200, "text/html", SETTINGS_HTML);
  });

  // Статус системы
  server.on("/status", HTTP_GET, []() {
    if (!checkAuth()) return;

    String json = "{";
    json += "\"wifi\":\"";
    json += WiFi.status() == WL_CONNECTED ? "connected\"," : "disconnected\",";
    json += "\"ip\":\"" + WiFi.localIP().toString() + "\",";
    json += "\"mosfet\":" + String(digitalRead(MOSFET_PIN)) + ",";
    json += "\"factor0\":" + factorJson(batteryVoltageFactor) + ",";
    json += "\"factor1\":" + factorJson(busVoltageFactor) + ",";
    json += "\"factor3\":" + factorJson(chargerVoltageFactor);
    json += "}";

    server.send(200, "application/json", json);
  });

  // Расширенный API оставляет legacy /status без изменения структуры.
  server.on("/api/status", HTTP_GET, []() {
    if (!checkAuth()) return;
    server.send(200, "application/json", makeApiStatus());
  });

  // Коэффициенты доступны только после успешной Basic Auth.
  server.on("/factors", HTTP_POST, []() {
    if (!checkAuth()) return;

    if (!server.hasArg("factor0") || !server.hasArg("factor1") ||
        !server.hasArg("factor3")) {
      server.send(400, "text/plain", "Missing factor field");
      return;
    }

    float batteryFactor;
    float busFactor;
    float chargerFactor;
    if (!parsePositiveFactor(server.arg("factor0"), batteryFactor) ||
        !parsePositiveFactor(server.arg("factor1"), busFactor) ||
        !parsePositiveFactor(server.arg("factor3"), chargerFactor)) {
      server.send(400, "text/plain", "Factors must be positive finite numbers");
      return;
    }

    saveVoltageFactors(batteryFactor, busFactor, chargerFactor);
    server.send(200, "text/plain", "OK");
  });

  // Порог используется только для подписи NO POWER и иллюстративной схемы.
  server.on("/charger-threshold", HTTP_POST, []() {
    if (!checkAuth()) return;
    if (!server.hasArg("threshold")) {
      server.send(400, "text/plain", "Missing threshold");
      return;
    }

    float threshold;
    if (!parsePositiveFactor(server.arg("threshold"), threshold)) {
      server.send(400, "text/plain", "Threshold must be a positive finite number or empty");
      return;
    }

    preferences.begin("ups", false);
    if (isfinite(threshold)) preferences.putFloat("chargerThreshold", threshold);
    else preferences.remove("chargerThreshold");
    preferences.end();
    chargerPresentThresholdV = threshold;
    server.send(200, "text/plain", "OK");
  });

  // Цвета физического RGB LED можно менять только через авторизованный API.
  server.on("/rgb", HTTP_POST, []() {
    if (!checkAuth()) return;

    const char* fields[] = {
      "initializing", "monitoring", "warning", "error",
      "wifiDisconnected", "otaUpdate"
    };
    if (!server.hasArg("commonAnode") ||
        (server.arg("commonAnode") != "0" &&
         server.arg("commonAnode") != "1")) {
      server.send(400, "text/plain", "commonAnode must be 0 or 1");
      return;
    }
    uint8_t redPin, greenPin, bluePin;
    if (!server.hasArg("redPin") || !server.hasArg("greenPin") ||
        !server.hasArg("bluePin") ||
        !parseRgbPin(server.arg("redPin"), redPin) ||
        !parseRgbPin(server.arg("greenPin"), greenPin) ||
        !parseRgbPin(server.arg("bluePin"), bluePin) ||
        redPin == greenPin || redPin == bluePin || greenPin == bluePin) {
      server.send(400, "text/plain", "RGB pins must be unique GPIO4, GPIO5, GPIO6 or GPIO7");
      return;
    }
    uint32_t colors[6];
    for (uint8_t i = 0; i < 6; ++i) {
      if (!server.hasArg(fields[i]) ||
          !parseRgbColor(server.arg(fields[i]), colors[i])) {
        server.send(400, "text/plain", "Colors must use #RRGGBB format");
        return;
      }
    }

    saveRgbColors(colors[0], colors[1], colors[2], colors[3], colors[4],
                  colors[5], server.arg("commonAnode") == "1",
                  redPin, greenPin, bluePin);
    server.send(200, "text/plain", "OK");
  });

  // Управление MOSFET
  server.on("/gpio", HTTP_POST, []() {
    if (!checkAuth()) return;

    if (!server.hasArg("value")) {
      server.send(400, "text/plain", "Missing value");
      return;
    }

    const String valueArg = server.arg("value");
    if (valueArg != "0" && valueArg != "1") {
      server.send(400, "text/plain", "Invalid value");
      return;
    }

    const int value = valueArg == "1" ? HIGH : LOW;
    digitalWrite(MOSFET_PIN, value);
    server.send(200, "text/plain", "OK");
  });

  // Страница обновления
  server.on("/update", HTTP_GET, []() {
    if (!checkAuth()) return;
    server.send_P(200, "text/html", UPDATE_HTML);
  });

  // Загрузка прошивки
  server.on("/update", HTTP_POST,
    []() {
      if (!checkAuth()) return;

      bool success = !Update.hasError();
      otaInProgress = false;

      server.send(success ? 200 : 500, "text/plain",
        success ? "Update successful. Rebooting..." :
                  "Update failed");

      if (success) {
        delay(500);
        ESP.restart();
      }
    },

    []() {
      // Проверяем авторизацию до обработки файла
      if (!checkAuth()) {
        return;
      }

      HTTPUpload& upload = server.upload();

      if (upload.status == UPLOAD_FILE_START) {
        Serial.printf("Update: %s\n", upload.filename.c_str());

        // Во время обновления MOSFET выключен
        digitalWrite(MOSFET_PIN, LOW);
        otaInProgress = true;
        updateRgbStatus(millis());

        if (!Update.begin(UPDATE_SIZE_UNKNOWN)) {
          otaInProgress = false;
          Update.printError(Serial);
        }
      }

      else if (upload.status == UPLOAD_FILE_WRITE) {
        if (Update.write(upload.buf, upload.currentSize) !=
            upload.currentSize) {
          Update.printError(Serial);
        }
      }

      else if (upload.status == UPLOAD_FILE_END) {
        if (Update.end(true)) {
          Serial.printf("Update complete: %u bytes\n",
                        upload.totalSize);
        } else {
          Update.printError(Serial);
        }
        otaInProgress = false;
      }

      else if (upload.status == UPLOAD_FILE_ABORTED) {
        Update.abort();
        otaInProgress = false;
      }
    }
  );

  server.begin();
  Serial.println("Web server ready");
}

void loop() {
  server.handleClient();
  const uint32_t nowMs = millis();
  pollVoltageInputs(nowMs);
  updateRgbStatus(nowMs);
}
