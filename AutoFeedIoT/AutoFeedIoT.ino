// /*********** NETWORK ***********/
// #define SERVO_OPEN  30
// #define SERVO_CLOSE 150

// #include <ESP8266WiFi.h>
// #include <ESP8266HTTPClient.h>
// #include <WiFiClientSecure.h>
// #include <Servo.h>
// #include "HX711.h"
// #include <time.h>
// #include "DHT.h"
// #include <ArduinoJson.h>
// #include <Ticker.h>
// #include <WiFiUdp.h>

// /*********** API CONFIGURATION ***********/
// const char* API_BASE         = "https://autofeedapi-gbgkhge5dpehhccy.eastasia-01.azurewebsites.net";
// #define EP_BARN_METRICS      "/api/Barn/metrics"
// #define EP_BARN_ALL_METRICS  "/api/Barn/all-metrics"
// #define EP_DATA_IOT          "/api/DataIoT"
// #define EP_FEEDING_RULE_BARN "/api/FeedingRule/barn/"
// #define EP_IOT_DEVICE_BARN   "/api/IoTDevice/%d/barn"
// #define EP_BARN_FOOD         "/api/Barn/food"
// #define EP_BARN_WATER        "/api/Barn/water"
// #define EP_ERROR_IOT         "/api/ErrorIoT"
// #define EP_BARN_IMAGE        "/api/BarnImage/"
// #define EP_IOT_DEVICE_OFFLINE "/api/IoTDevice/%d/offline"
// #define EP_IOT_DEVICE_ONLINE  "/api/IoTDevice/%d/online"

// /*********** ESP32-CAM CONFIGURATION ***********/
// String ESP32_CAM_IP = "";  // Will be received via UDP broadcast
// WiFiUDP udp;
// const unsigned int UDP_PORT = 4210;

// int MY_BARN_ID = -1;

// const int TEMP_DEVICE_ID   = 1;
// const int HUMID_DEVICE_ID  = 1;
// const int WEIGHT_DEVICE_ID = 2;
// const int WATER_DEVICE_ID  = 3; 

// const int ALL_DEVICE_IDS[] = { TEMP_DEVICE_ID, WEIGHT_DEVICE_ID, WATER_DEVICE_ID };
// const int DEVICE_ID_COUNT  = 3;

// /*********** PIN DEFINITIONS ***********/
// #define SERVO_PIN         D7
// #define PUMP_PIN          D1
// #define ULTRASONIC_TRIG   D0
// #define ULTRASONIC_ECHO   D8
// // #define WATER_SENSOR_PIN  A0  // Comment - using ultrasonic instead
// #define HX_DT             D5
// #define HX_SCK            D6
// #define LED_GREEN         D2
// #define LED_RED           D3
// #define DHTPIN            D4
// #define DHTTYPE           DHT11

// /*********** ULTRASONIC CALIBRATION ***********/
// // !! ĐO THỰC TẾ VÀ ĐIỀU CHỈNH 2 GIÁ TRỊ NÀY !!
// // Bật Serial Monitor, quan sát dòng "DEBUG: median=X.XX cm"
// // Khi bể RỖng hoàn toàn  → gán số đo vào MAX_WATER_DISTANCE
// // Khi bể ĐẦY hoàn toàn   → gán số đo vào MIN_WATER_DISTANCE
// #define MAX_WATER_DISTANCE  16.0f   // cm: khoảng cách sensor → đáy bể (bể rỗng)
// #define MIN_WATER_DISTANCE  10.0f   // cm: khoảng cách sensor → mặt nước đầy
// #define SENSOR_SAMPLES      3      // Số lần đo lấy median mỗi chu kỳ

// /*********** OBJECTS ***********/
// Servo myServo;
// HX711 scale;
// DHT dht(DHTPIN, DHTTYPE);

// /*********** TICKERS ***********/
// Ticker timerUpdateSensors;
// Ticker timerCheckWater;
// Ticker timerCheckSensorError;
// Ticker timerReadClimate;
// Ticker timerCheckFeedSchedule;
// Ticker timerFetchSchedule;
// Ticker timerValidateBarn;
// Ticker timerPumpOff;
// Ticker timerSendSensorData;

// /*********** TICKER FLAGS ***********/
// volatile bool doUpdateSensors     = false;
// volatile bool doCheckWater        = false;
// volatile bool doCheckSensorError  = false;
// volatile bool doReadClimate       = false;
// volatile bool doCheckFeedSchedule = false;
// volatile bool doFetchSchedule     = false;
// volatile bool doValidateBarn      = false;
// volatile bool doSendSensorData    = false;

// /*********** TICKER CALLBACKS ***********/
// void tickUpdateSensors()     { doUpdateSensors = true; }
// void tickCheckWater()        { doCheckWater = true; }
// void tickCheckSensorError()  { doCheckSensorError = true; }
// void tickReadClimate()       { doReadClimate = true; }
// void tickCheckFeedSchedule() { doCheckFeedSchedule = true; }
// void tickFetchSchedule()     { doFetchSchedule = true; }
// void tickValidateBarn()      { doValidateBarn = true; }
// void tickSendSensorData()    { doSendSensorData = true; }

// /*********** GLOBAL VARIABLES ***********/
// bool manualPumpRunning = false;
// bool systemError       = false;
// bool testSensorError   = false;
// bool barnError         = false;
// bool feedingInProgress = false;
// bool hxOfflineSet      = false;
// bool dhtOfflineSet     = false;
// bool pumpOfflineSet    = false;
// bool hxOnlineSet       = false;
// bool dhtOnlineSet      = false;
// bool pumpOnlineSet     = false;
// bool normalOperationStarted = false;
// bool pumpJustFinished  = false;
// unsigned long lastHX711OkTime = 0;
// int hxNotReadyCount    = 0;

// char ssid[] = "LAPTOP-GUCKS";
// char pass[] = "Dava3577@";

// // char ssid[] = "DucVietAnh";
// // char pass[] = "haianhem0305";

// float calibration_factor = -7050;
// int waterToday   = 0;
// float lastWeight = 0;
// bool autoMode    = true;
// int manualFoodAmount = 7;
// float FOOD_TOLERANCE = 0.7;
// float foodToday  = 0;

// /*********** SENSOR DATA STORAGE (FOR BATCH SENDING) ***********/
// float lastTemp      = 0;
// float lastHumidity  = 0;
// int lastWaterLevel  = 0;

// /*********** LAST SENT VALUES (FOR CHANGE DETECTION) ***********/
// float lastSentWeight    = -1;
// int lastSentWaterLevel  = -1;
// float lastSentTemp      = -999;
// float lastSentHumidity  = -999;

// /*********** ALERT VARIABLES ***********/
// int dhtFailCount              = 0;
// bool dhtError                 = false;
// bool pumpError                = false;
// unsigned long pumpOnStartTime = 0;
// #define PUMP_ALERT_TIMEOUT    30000   // 30s pump ON without water rising
// #define AUTO_PUMP_DURATION     10000  // 10s auto pump duration
// #define DHT_FAIL_THRESHOLD    2       // 2 consecutive failures (~30s)
// bool checkFoodAfterFeed       = false;
// unsigned long lastFeedEndTime = 0;
// #define FOOD_CHECK_DELAY      120000  // 2 minutes
// bool foodEmptyAlert           = false;

// /*********** NON-BLOCKING TIMING VARIABLES ***********/
// unsigned long delayHX711StartTime    = 0;
// unsigned long delayRetryStartTime    = 0;
// unsigned long delayServoStartTime    = 0;
// unsigned long delayFeedLoopStartTime = 0;
// bool delayHX711Active = false;
// bool delayRetryActive = false;
// bool delayServoActive = false;

// /*********** SCHEDULE VARIABLES ***********/
// #define MAX_SLOTS 10
// int feedHours[MAX_SLOTS]     = {};
// int feedMinutes[MAX_SLOTS]   = {};
// float feedAmounts[MAX_SLOTS] = {};
// int feedRuleIds[MAX_SLOTS]   = {};
// int feedSlotIds[MAX_SLOTS]   = {};
// bool fedToday[MAX_SLOTS]     = {};
// int feedSlotCount             = 0;
// int lastDay                   = -1;
// int lastFeedMinute            = -1;
// bool scheduleActive           = false;

// /*********** FORWARD DECLARATIONS ***********/
// bool hasValidTime();
// void feedBySchedule(int ruleId, int slotId);
// void fetchSchedule();
// void startNormalOperation();
// void restoreFedToday();
// void sendAlert(int deviceId, const char* alertType, const char* message, const char* severity);
// void capturePhoto(int ruleId, int slotId);
// void tickPumpOff();
// int readWaterLevel();
// void sendWaterData(int percent);
// void sendWeightData(float weight);
// void sendClimateData(float temp, float humidity);
// void sendSensorDataBatch();
// void setDeviceOffline(int deviceId);
// void checkUDPBroadcast();
// void resetCamera();

// void tickPumpOff() {
//   digitalWrite(PUMP_PIN, LOW);
//   pumpOnStartTime = 0;
//   pumpError = false;
//   waterToday++;
//   Serial.println("AUTO: Pump OFF (water >= 60%)");
// }

// /*********** RESET ESP32-CAM ***********/
// void resetCamera() {
//   if (ESP32_CAM_IP == "") {
//     Serial.println("resetCamera: No camera IP known, skipping reset");
//     return;
//   }

//   Serial.printf("Resetting ESP32-CAM at %s...\n", ESP32_CAM_IP.c_str());

//   WiFiClient client;
//   HTTPClient http;
//   String url = String("http://") + ESP32_CAM_IP + "/reset";

//   if (!http.begin(client, url)) {
//     Serial.println("resetCamera: http.begin failed");
//     return;
//   }

//   http.setTimeout(5000);
//   int code = http.GET();
//   Serial.printf("resetCamera: HTTP %d\n", code);
//   http.end();
//   client.stop();
// }

// /*********** UDP BROADCAST LISTENING ***********/
// void checkUDPBroadcast() {
//   int packetSize = udp.parsePacket();
//   if (packetSize) {
//     char packet[255];
//     int len = udp.read(packet, 255);
//     if (len > 0) packet[len] = '\0';

//     String message = String(packet);
//     Serial.printf("UDP received: %s\n", message.c_str());

//     // Check if this is ESP32-CAM broadcast
//     if (message.startsWith("ESP32CAM:")) {
//       String ip = message.substring(9);  // Remove "ESP32CAM:" prefix
//       Serial.printf("Received ESP32-CAM IP via UDP: %s\n", ip.c_str());

//       ESP32_CAM_IP = ip;
//       Serial.printf("ESP32-CAM IP updated via UDP: %s\n", ESP32_CAM_IP.c_str());
//     }
//   }
// }

// /*********** GET BARN ID FOR DEVICE ***********/
// int getBarnIdForDevice(int deviceId) {
//   if (WiFi.status() != WL_CONNECTED) {
//     Serial.println("getBarnIdForDevice: WiFi not connected");
//     return -1;
//   }

//   WiFiClientSecure client;
//   client.setInsecure();
//   client.setBufferSizes(1024, 1024);
//   HTTPClient http;
//   char path[64];
//   snprintf(path, sizeof(path), EP_IOT_DEVICE_BARN, deviceId);
//   String url = String(API_BASE) + path;
//   Serial.print("getBarnIdForDevice URL: "); Serial.println(url);

//   if (!http.begin(client, url)) {
//     Serial.println("getBarnIdForDevice: http.begin failed");
//     return -1;
//   }

//   http.setTimeout(10000);
//   int code = http.GET();
//   if (code != 200) {
//     Serial.printf("getBarnIdForDevice: deviceId=%d failed, HTTP %d\n", deviceId, code);
//     http.end();
//     return -1;
//   }

//   String payload = http.getString();
//   http.end();
//   client.stop();

//   DynamicJsonDocument doc(1024);
//   DeserializationError err = deserializeJson(doc, payload);
//   if (err) {
//     Serial.printf("getBarnIdForDevice: JSON parse error: %s\n", err.c_str());
//     return -1;
//   }

//   if (!doc["status"].as<bool>()) {
//     Serial.println("getBarnIdForDevice: API returned status=false");
//     return -1;
//   }

//   int barnId = doc["data"]["barnId"].as<int>();
//   Serial.printf("getBarnIdForDevice: deviceId=%d -> barnId=%d\n", deviceId, barnId);
//   return barnId;
// }

// /*********** RESOLVE & VALIDATE BARN ID ***********/
// bool resolveAndValidateBarnId() {
//   Serial.println("=== Resolving barn ID from all devices ===");
//   int resolvedBarnId = -1;

//   for (int i = 0; i < DEVICE_ID_COUNT; i++) {
//     int deviceId = ALL_DEVICE_IDS[i];
//     int barnId = getBarnIdForDevice(deviceId);

//     if (barnId == -1) {
//       Serial.printf("  Device %d: FAILED to get barnId\n", deviceId);
//       barnError   = true;
//       systemError = true;
//       digitalWrite(LED_GREEN, LOW);
//       digitalWrite(LED_RED, HIGH);
//       return false;
//     }

//     if (resolvedBarnId == -1) {
//       resolvedBarnId = barnId;
//       Serial.printf("  Device %d: barnId=%d (reference)\n", deviceId, barnId);
//     } else if (barnId != resolvedBarnId) {
//       Serial.printf("  Device %d: barnId=%d MISMATCH (expected %d)!\n",
//                     deviceId, barnId, resolvedBarnId);
//       barnError   = true;
//       systemError = true;
//       digitalWrite(LED_GREEN, LOW);
//       digitalWrite(LED_RED, HIGH);
//       return false;
//     } else {
//       Serial.printf("  Device %d: barnId=%d (OK)\n", deviceId, barnId);
//     }
//   }

//   MY_BARN_ID = resolvedBarnId;
//   barnError  = false;
//   Serial.printf("=== Barn ID resolved: %d ===\n", MY_BARN_ID);
//   return true;
// }

// /*********** START NORMAL OPERATION ***********/
// void startNormalOperation() {
//   if (normalOperationStarted) {
//     Serial.println("Normal operation already started - skipping re-initialization");
//     return;
//   }

//   fetchSchedule();
//   restoreFedToday();

//   timerUpdateSensors.attach(2,      tickUpdateSensors);
//   timerCheckWater.attach(1,         tickCheckWater);
//   timerCheckSensorError.attach(5,   tickCheckSensorError);
//   timerReadClimate.attach(2,        tickReadClimate);
//   timerCheckFeedSchedule.attach(20, tickCheckFeedSchedule);
//   timerFetchSchedule.attach(60,     tickFetchSchedule);
//   timerSendSensorData.attach(5,     tickSendSensorData);

//   normalOperationStarted = true;
//   Serial.println("Normal operation started");
// }

// /*********** RESTORE FED TODAY ON BOOT ***********/
// void restoreFedToday() {
//   if (!hasValidTime() || feedSlotCount == 0) return;

//   time_t now = time(nullptr);
//   struct tm* t = localtime(&now);
//   int currentHour        = t->tm_hour;
//   int currentMinute      = t->tm_min;
//   int currentDay         = t->tm_mday;
//   int currentTotalMinute = currentHour * 60 + currentMinute;

//   lastDay = currentDay;

//   for (int i = 0; i < feedSlotCount; i++) {
//     int slotTotalMinute = feedHours[i] * 60 + feedMinutes[i];
//     if (currentTotalMinute > slotTotalMinute) {
//       fedToday[i] = true;
//       Serial.printf("Slot %d (%02d:%02d) already passed — skipping\n",
//         i, feedHours[i], feedMinutes[i]);
//     } else {
//       fedToday[i] = false;
//       Serial.printf("Slot %d (%02d:%02d) still upcoming\n",
//         i, feedHours[i], feedMinutes[i]);
//     }
//   }
// }

// /*********** FETCH SCHEDULE ***********/
// void fetchSchedule() {
//   if (MY_BARN_ID == -1) {
//     Serial.println("fetchSchedule: barnId not resolved yet, skipping");
//     return;
//   }
//   if (WiFi.status() != WL_CONNECTED) return;

//   // Skip if pump is running to avoid blocking pump operation
//   if (digitalRead(PUMP_PIN) == HIGH) {
//     Serial.println("fetchSchedule: pump running, skipping");
//     return;
//   }

//   WiFiClientSecure client;
//   client.setInsecure();
//   client.setBufferSizes(1024, 1024);
//   HTTPClient http;
//   String url = String(API_BASE) + EP_FEEDING_RULE_BARN + String(MY_BARN_ID);
//   Serial.print("fetchSchedule URL: "); Serial.println(url);

//   if (!http.begin(client, url)) {
//     Serial.println("fetchSchedule: http.begin failed");
//     return;
//   }

//   http.setTimeout(3000);
//   int code = http.GET();
//   if (code != 200) {
//     Serial.print("fetchSchedule failed. Code: "); Serial.println(code);
//     http.end();
//     client.stop();
//     return;
//   }

//   String payload = http.getString();
//   http.end();
//   client.stop();

//   DynamicJsonDocument doc(8192);
//   DeserializationError err = deserializeJson(doc, payload);
//   if (err) {
//     Serial.print("JSON parse error: "); Serial.println(err.c_str());
//     return;
//   }

//   time_t now = time(nullptr);
//   struct tm* tmNow = localtime(&now);
//   int todayYear  = tmNow->tm_year + 1900;
//   int todayMonth = tmNow->tm_mon + 1;
//   int todayDay   = tmNow->tm_mday;
//   int todayInt   = todayYear * 10000 + todayMonth * 100 + todayDay;

//   feedSlotCount  = 0;
//   scheduleActive = false;

//   JsonArray rules = doc.as<JsonArray>();
//   for (JsonObject rule : rules) {
//     String ruleStatus = rule["status"].as<String>();
//     if (ruleStatus != "active") {
//       Serial.printf("Rule %d skipped (status: %s)\n",
//         rule["ruleId"].as<int>(), ruleStatus.c_str());
//       continue;
//     }

//     String startDate = rule["startDate"].as<String>();
//     String endDate   = rule["endDate"].as<String>();
//     int startInt = startDate.substring(0,4).toInt() * 10000
//                  + startDate.substring(5,7).toInt() * 100
//                  + startDate.substring(8,10).toInt();
//     int endInt   = endDate.substring(0,4).toInt() * 10000
//                  + endDate.substring(5,7).toInt() * 100
//                  + endDate.substring(8,10).toInt();

//     if (todayInt < startInt || todayInt > endInt) {
//       Serial.printf("Rule %d skipped (out of date range)\n", rule["ruleId"].as<int>());
//       continue;
//     }

//     scheduleActive = true;
//     Serial.printf("Rule %d active\n", rule["ruleId"].as<int>());

//     JsonArray details = rule["details"].as<JsonArray>();
//     int slotNum = 1;
//     for (JsonObject slot : details) {
//       if (feedSlotCount >= MAX_SLOTS) break;
//       if (!slot["status"].as<bool>()) { slotNum++; continue; }
//       feedHours[feedSlotCount]   = slot["feedHour"].as<int>();
//       feedMinutes[feedSlotCount] = slot["feedMinute"].as<int>();
//       feedAmounts[feedSlotCount] = slot["amount"].as<float>();
//       feedRuleIds[feedSlotCount] = rule["ruleId"].as<int>();
//       feedSlotIds[feedSlotCount] = slotNum;
//       feedSlotCount++;
//       slotNum++;
//     }
//   }

//   if (!scheduleActive) {
//     Serial.println("No active rules found for today");
//     feedSlotCount = 0;
//     return;
//   }

//   Serial.print("Schedule fetched. Active slots: "); Serial.println(feedSlotCount);
//   for (int i = 0; i < feedSlotCount; i++) {
//     Serial.printf("  Slot %d: %02d:%02d — %.1fg\n",
//       i, feedHours[i], feedMinutes[i], feedAmounts[i]);
//   }

//   restoreFedToday();
// }

// /*********** CHECK FEED SCHEDULE ***********/
// void checkFeedSchedule() {
//   if (!scheduleActive || feedSlotCount == 0) return;
//   if (!hasValidTime()) return;
//   if (feedingInProgress) return;

//   time_t now = time(nullptr);
//   struct tm* t = localtime(&now);
//   int currentHour        = t->tm_hour;
//   int currentMinute      = t->tm_min;
//   int currentDay         = t->tm_mday;
//   int currentTotalMinute = currentHour * 60 + currentMinute;

//   if (currentDay != lastDay) {
//     for (int i = 0; i < MAX_SLOTS; i++) fedToday[i] = false;
//     lastDay        = currentDay;
//     lastFeedMinute = -1;
//     foodToday      = 0;
//     Serial.println("New day — feed flags reset");
//   }

//   if (currentTotalMinute == lastFeedMinute) {
//     if (feedingInProgress) feedingInProgress = false;
//     return;
//   }

//   for (int i = 0; i < feedSlotCount; i++) {
//     int slotTotalMinute = feedHours[i] * 60 + feedMinutes[i];
//     if (!fedToday[i] &&
//         currentTotalMinute >= slotTotalMinute &&
//         lastFeedMinute < slotTotalMinute) {
//       Serial.printf("Triggering slot %d: %02d:%02d — %.1fg\n",
//         i, feedHours[i], feedMinutes[i], feedAmounts[i]);
//       manualFoodAmount  = (int)feedAmounts[i];
//       feedingInProgress = true;
//       feedBySchedule(feedRuleIds[i], feedSlotIds[i]);
//       feedingInProgress = false;  // Reset flag after feeding completes
//       fedToday[i]    = true;
//       lastFeedMinute = currentTotalMinute;
//       break;  // Only trigger one slot per check to avoid rapid multiple feeds
//     }
//   }
// }

// /*********** SEND ALERT ***********/
// void sendAlert(int deviceId, const char* alertType, const char* message, const char* severity) {
//   Serial.printf("!!! ALERT [%s][%s]: %s !!!\n", alertType, severity, message);
//   digitalWrite(LED_RED, HIGH);

//   if (WiFi.status() == WL_CONNECTED && MY_BARN_ID != -1) {
//     WiFiClientSecure client;
//     client.setInsecure();
//     client.setBufferSizes(1024, 1024);
//     HTTPClient http;
//     String url = String(API_BASE) + EP_ERROR_IOT;
//     if (http.begin(client, url)) {
//       http.addHeader("Content-Type", "application/json");
//       http.setTimeout(2000);
//       String payload = "{\"deviceId\":" + String(deviceId) +
//                        ",\"barnId\":" + String(MY_BARN_ID) +
//                        ",\"errorMessage\":\"" + String(message) +
//                        "\",\"severity\":\"" + String(severity) + "\"}";
//       int code = http.POST(payload);
//       Serial.printf("POST ErrorIoT [%s]: %d\n", alertType, code);
//       http.end(); client.stop();
//     }
//   }
// }

// /*********** READ CLIMATE ***********/
// void readClimate() {
//   float h = dht.readHumidity();
//   float t = dht.readTemperature();

//   if (isnan(h) || isnan(t)) {
//     dhtFailCount++;
//     Serial.printf("Error: Cannot read from DHT11! (fail count: %d)\n", dhtFailCount);
//     if (dhtFailCount >= DHT_FAIL_THRESHOLD && !dhtError) {
//       dhtError = true;
//       sendAlert(TEMP_DEVICE_ID, "DHT11", "Temperature/humidity sensor failed to read values", "high");
//     }
//     return;
//   }

//   if (dhtError) {
//     dhtError = false;
//     Serial.println("DHT11 sensor recovered");
//   }
//   dhtFailCount = 0;

//   lastTemp     = t;
//   lastHumidity = h;
//   Serial.printf("--- CLIMATE --- Temp: %.1fC | Humidity: %.1f%%\n", t, h);
// }

// /*********** WEIGHT & FEEDING ***********/
// float getWeight() {
//   if (!scale.is_ready()) {
//     hxNotReadyCount++;
//     return lastWeight;
//   }
//   hxNotReadyCount = 0;
//   lastHX711OkTime = millis();
//   float weight = scale.get_units(5);
//   if (weight < 0) weight = 0;
//   lastWeight = weight;
//   return weight;
// }

// void feedBySchedule(int ruleId, int slotId) {
//   if (systemError) {
//     Serial.println("BLOCKED: SENSOR ERROR -> FEED STOP");
//     myServo.write(SERVO_CLOSE);
//     return;
//   }

//   float currentWeight = getWeight();
//   float target = currentWeight + manualFoodAmount;
//   Serial.printf("feedBySchedule: current=%.1fg, adding=%.1fg, target=%.1fg\n",
//     currentWeight, (float)manualFoodAmount, target);

//   myServo.write(SERVO_OPEN);
//   int safeCount = 0;
//   while (true) {
//     if (systemError) break;
//     if (getWeight() >= target - FOOD_TOLERANCE) break;
//     delayFeedLoopStartTime = millis();
//     while (millis() - delayFeedLoopStartTime < 10) {
//       yield();
//     }
//     if (++safeCount > 500) break;
//   }
//   myServo.write(SERVO_CLOSE);
//   delayServoStartTime = millis();
//   delayServoActive = true;
//   while (delayServoActive && millis() - delayServoStartTime < 1500) {
//     yield();
//     delay(10);
//   }
//   delayServoActive = false;
//   capturePhoto(ruleId, slotId);

//   float finalWeight = getWeight();
//   float added = finalWeight - currentWeight;
//   if (added > 0) {
//     foodToday += added;
//     Serial.printf("Added %.1fg, total today: %.1fg\n", added, foodToday);
//   }

//   if (WiFi.status() == WL_CONNECTED) {
//     { // PATCH barn food amount
//       WiFiClientSecure client;
//       client.setInsecure();
//       client.setBufferSizes(1024, 1024);
//       HTTPClient http;
//       String url = String(API_BASE) + EP_BARN_FOOD;
//       if (http.begin(client, url)) {
//         http.addHeader("Content-Type", "application/json");
//         http.setTimeout(2000);
//         String payload = "{\"barnId\":" + String(MY_BARN_ID) +
//                          ",\"foodAmount\":" + String(finalWeight) + "}";
//         int code = http.sendRequest("PATCH", payload);
//         Serial.print("PATCH Barn food: "); Serial.println(code);
//         http.end(); client.stop();
//       }
//     }
//     { // POST DataIoT weight after feeding
//       WiFiClientSecure client;
//       client.setInsecure();
//       client.setBufferSizes(1024, 1024);
//       HTTPClient http;
//       String url = String(API_BASE) + EP_DATA_IOT;
//       if (http.begin(client, url)) {
//         http.addHeader("Content-Type", "application/json");
//         http.setTimeout(2000);
//         String payload = "{\"barnId\":" + String(MY_BARN_ID) +
//                          ",\"deviceId\":" + String(WEIGHT_DEVICE_ID) +
//                          ",\"value\":" + String(finalWeight) +
//                          ",\"description\":\"food weight after feeding\"}";
//         int code = http.POST(payload);
//         Serial.print("POST DataIoT food weight: "); Serial.println(code);
//         http.end(); client.stop();
//       }
//     }
//     { // POST DataIoT food today
//       WiFiClientSecure client;
//       client.setInsecure();
//       client.setBufferSizes(1024, 1024);
//       HTTPClient http;
//       String url = String(API_BASE) + EP_DATA_IOT;
//       if (http.begin(client, url)) {
//         http.addHeader("Content-Type", "application/json");
//         http.setTimeout(2000);
//         String payload = "{\"barnId\":" + String(MY_BARN_ID) +
//                          ",\"deviceId\":" + String(WEIGHT_DEVICE_ID) +
//                          ",\"value\":" + String(foodToday) +
//                          ",\"description\":\"food today\"}";
//         int code = http.POST(payload);
//         Serial.print("POST DataIoT food today: "); Serial.println(code);
//         http.end(); client.stop();
//       }
//     }
//   }

//   checkFoodAfterFeed = true;
//   lastFeedEndTime    = millis();
//   foodEmptyAlert     = false;
//   Serial.println("Food check scheduled in 2 minutes");
// }

// /*********** WATER LEVEL (ULTRASONIC) ***********/
// int readWaterLevel() {
//   float distances[SENSOR_SAMPLES];
//   int validCount = 0;

//   for (int i = 0; i < SENSOR_SAMPLES; i++) {
//     // Tạo trigger pulse sạch
//     digitalWrite(ULTRASONIC_TRIG, LOW);
//     delayMicroseconds(4);
//     digitalWrite(ULTRASONIC_TRIG, HIGH);
//     delayMicroseconds(10);
//     digitalWrite(ULTRASONIC_TRIG, LOW);

//     yield();  // Tránh watchdog reset
//     long duration = pulseIn(ULTRASONIC_ECHO, HIGH, 30000);  // Timeout 30ms

//     // Bỏ qua nếu không nhận được echo
//     if (duration == 0) {
//       Serial.printf("  Sample %d: no echo (timeout)\n", i);
//       delay(30);
//       continue;
//     }

//     float d = (float)duration / 29.0f / 2.0f;  // distance = duration / 29 / 2

//     // Chỉ chấp nhận giá trị trong khoảng hợp lệ
//     // Cho phép dưới MIN một chút và trên MAX một chút để tránh mất mẫu
//     if (d >= (MIN_WATER_DISTANCE - 0.5f) && d <= (MAX_WATER_DISTANCE + 1.0f)) {
//       distances[validCount++] = d;
//       Serial.printf("  Sample %d: %.2f cm (valid)\n", i, d);
//     } else {
//       Serial.printf("  Sample %d: %.2f cm (out of range, skipped)\n", i, d);
//     }

//     delay(30);  // HC-SR04 cần tối thiểu 30ms giữa 2 lần đo
//   }

//   // Không có mẫu hợp lệ → giữ nguyên giá trị cũ
//   if (validCount == 0) {
//     Serial.println("WARN: No valid ultrasonic readings — keeping last value");
//     return lastWaterLevel;
//   }

//   // Sắp xếp tăng dần để lấy median (loại bỏ nhiễu tốt hơn trung bình)
//   for (int i = 0; i < validCount - 1; i++) {
//     for (int j = i + 1; j < validCount; j++) {
//       if (distances[i] > distances[j]) {
//         float tmp    = distances[i];
//         distances[i] = distances[j];
//         distances[j] = tmp;
//       }
//     }
//   }
//   float median = distances[validCount / 2];

//   Serial.printf("DEBUG: median=%.2f cm (%d/%d samples valid)\n",
//                 median, validCount, SENSOR_SAMPLES);

//   // Clamp median vào khoảng calibration
//   if (median < MIN_WATER_DISTANCE) median = MIN_WATER_DISTANCE;
//   if (median > MAX_WATER_DISTANCE) median = MAX_WATER_DISTANCE;

//   // Tính phần trăm:
//   // distance nhỏ (gần sensor) = mặt nước cao = % cao
//   // distance lớn (xa sensor)  = mặt nước thấp = % thấp
//   int percent = (int)(
//     (MAX_WATER_DISTANCE - median) /
//     (MAX_WATER_DISTANCE - MIN_WATER_DISTANCE) * 100.0f
//   );
//   percent = constrain(percent, 0, 100);

//   lastWaterLevel = percent;
//   Serial.printf("Water level: %d%%\n", percent);
//   return percent;
// }

// void sendWaterData(int percent) {
//   if (WiFi.status() != WL_CONNECTED) return;

//   WiFiClientSecure client;
//   client.setInsecure();
//   client.setBufferSizes(1024, 1024);
//   HTTPClient http;
//   String url = String(API_BASE) + EP_BARN_WATER;
//   if (http.begin(client, url)) {
//     http.addHeader("Content-Type", "application/json");
//     http.setTimeout(2000);
//     String payload = "{\"barnId\":" + String(MY_BARN_ID) +
//                      ",\"waterAmount\":" + String(percent) + "}";
//     int code = http.sendRequest("PATCH", payload);
//     Serial.print("PATCH Barn water: "); Serial.println(code);
//     http.end(); client.stop();
//   }
// }

// void checkWater() {
//   int percent = readWaterLevel();

//   if (autoMode && !systemError) {
//     // Bật bơm khi nước < 20%
//     if (percent < 20 && digitalRead(PUMP_PIN) == LOW) {
//       digitalWrite(PUMP_PIN, HIGH);
//       pumpOnStartTime = millis();
//       pumpError = false;
//       pumpJustFinished = false;
//       Serial.println("AUTO: Pump ON (water < 20%)");
//     }
    
//     // Tắt bơm khi nước >= 60%
//     if (percent >= 60 && digitalRead(PUMP_PIN) == HIGH) {
//       digitalWrite(PUMP_PIN, LOW);
//       pumpOnStartTime = 0;
//       waterToday++;
//       pumpJustFinished = true;
//       Serial.println("AUTO: Pump OFF (water >= 60%)");
//     }
//   }

//   // Phát hiện bơm lỗi: chạy >30s mà nước vẫn <= 15%
//   if (digitalRead(PUMP_PIN) == HIGH && pumpOnStartTime > 0 &&
//       millis() - pumpOnStartTime > PUMP_ALERT_TIMEOUT &&
//       percent <= 20 && !pumpError) {
//     pumpError = true;
//     sendAlert(WATER_DEVICE_ID, "PUMP",
//               "Pump is running but water level not rising (<=15%)", "high");
//   }

//   // Nếu có lỗi hệ thống → tắt bơm ngay
//   if (systemError) {
//     digitalWrite(PUMP_PIN, LOW);
//     pumpJustFinished = true;
//   }
// }

// void sendWeightData(float weight) {
//   if (WiFi.status() != WL_CONNECTED) return;

//   WiFiClientSecure client;
//   client.setInsecure();
//   client.setBufferSizes(1024, 1024);
//   HTTPClient http;
//   String url = String(API_BASE) + EP_BARN_FOOD;
//   if (http.begin(client, url)) {
//     http.addHeader("Content-Type", "application/json");
//     http.setTimeout(2000);
//     String payload = "{\"barnId\":" + String(MY_BARN_ID) +
//                      ",\"foodAmount\":" + String(weight) + "}";
//     int code = http.sendRequest("PATCH", payload);
//     Serial.print("PATCH Barn food: "); Serial.println(code);
//     http.end(); client.stop();
//   }
// }

// void sendClimateData(float temp, float humidity) {
//   if (WiFi.status() != WL_CONNECTED) return;

//   WiFiClientSecure client;
//   client.setInsecure();
//   client.setBufferSizes(1024, 1024);
//   HTTPClient http;
//   String url = String(API_BASE) + EP_BARN_METRICS;
//   if (http.begin(client, url)) {
//     http.addHeader("Content-Type", "application/json");
//     http.setTimeout(2000);
//     String payload = "{\"barnId\":" + String(MY_BARN_ID) +
//                      ",\"temperature\":" + String(temp) +
//                      ",\"humidity\":" + String(humidity) + "}";
//     int code = http.sendRequest("PATCH", payload);
//     Serial.print("PATCH Barn metrics: "); Serial.println(code);
//     http.end(); client.stop();
//   }
// }

// void sendAllMetrics(float food, float water, float temp, float humid) {
//   if (WiFi.status() != WL_CONNECTED) return;

//   WiFiClientSecure client;
//   client.setInsecure();
//   client.setBufferSizes(1024, 1024);
//   HTTPClient http;
//   String url = String(API_BASE) + EP_BARN_ALL_METRICS;
//   if (http.begin(client, url)) {
//     http.addHeader("Content-Type", "application/json");
//     http.setTimeout(2000);
//     String payload = "{\"barnId\":" + String(MY_BARN_ID) +
//                      ",\"foodAmount\":" + String(food) +
//                      ",\"waterAmount\":" + String(water) +
//                      ",\"temperature\":" + String(temp) +
//                      ",\"humidity\":" + String(humid) + "}";
//     int code = http.sendRequest("PATCH", payload);
//     Serial.print("PATCH Barn all-metrics: "); Serial.println(code);
//     http.end(); client.stop();
//   }
// }

// void sendSensorDataBatch() {
//   // Skip sending if pump is currently running to avoid blocking
//   if (digitalRead(PUMP_PIN) == HIGH) {
//     Serial.println("--- Pump running, skipping sensor data send ---");
//     return;
//   }

//   // Check if any value has changed since last send
//   bool weightChanged = (abs(lastWeight - lastSentWeight) > 0.5);
//   bool waterChanged = (lastWaterLevel != lastSentWaterLevel);
//   bool tempChanged = (abs(lastTemp - lastSentTemp) > 0.5);
//   bool humidityChanged = (abs(lastHumidity - lastSentHumidity) > 1.0);

//   // Always send if pump just finished (to update water level after pumping)
//   if (!pumpJustFinished && !weightChanged && !waterChanged && !tempChanged && !humidityChanged) {
//     Serial.println("--- No data changed, skipping sensor data send ---");
//     return;
//   }

//   Serial.println("--- Sending batch sensor data ---");
//   sendAllMetrics(lastWeight, (float)lastWaterLevel, lastTemp, lastHumidity);

//   // Update last sent values
//   lastSentWeight = lastWeight;
//   lastSentWaterLevel = lastWaterLevel;
//   lastSentTemp = lastTemp;
//   lastSentHumidity = lastHumidity;

//   Serial.println("--- Batch sensor data sent ---");

//   // Reset flag after sending data once after pump finishes
//   if (pumpJustFinished) {
//     pumpJustFinished = false;
//   }
// }

// /*********** SET DEVICE OFFLINE ***********/
// void setDeviceOffline(int deviceId) {
//   if (WiFi.status() != WL_CONNECTED) {
//     Serial.println("setDeviceOffline: WiFi not connected");
//     return;
//   }

//   WiFiClientSecure client;
//   client.setInsecure();
//   client.setBufferSizes(1024, 1024);
//   HTTPClient http;
//   char path[64];
//   snprintf(path, sizeof(path), EP_IOT_DEVICE_OFFLINE, deviceId);
//   String url = String(API_BASE) + path;
//   Serial.print("setDeviceOffline URL: "); Serial.println(url);

//   if (!http.begin(client, url)) {
//     Serial.println("setDeviceOffline: http.begin failed");
//     return;
//   }

//   http.addHeader("Content-Type", "application/json");
//   http.setTimeout(5000);
//   int code = http.sendRequest("PATCH", "{}");
//   Serial.printf("setDeviceOffline: deviceId=%d, HTTP %d\n", deviceId, code);
//   http.end();
//   client.stop();
// }

// void setDeviceOnline(int deviceId) {
//   if (WiFi.status() != WL_CONNECTED) {
//     Serial.println("setDeviceOnline: WiFi not connected");
//     return;
//   }

//   WiFiClientSecure client;
//   client.setInsecure();
//   client.setBufferSizes(1024, 1024);
//   HTTPClient http;
//   char path[64];
//   snprintf(path, sizeof(path), EP_IOT_DEVICE_ONLINE, deviceId);
//   String url = String(API_BASE) + path;
//   Serial.print("setDeviceOnline URL: "); Serial.println(url);

//   if (!http.begin(client, url)) {
//     Serial.println("setDeviceOnline: http.begin failed");
//     return;
//   }

//   http.addHeader("Content-Type", "application/json");
//   http.setTimeout(5000);
//   int code = http.sendRequest("PATCH", "{}");
//   Serial.printf("setDeviceOnline: deviceId=%d, HTTP %d\n", deviceId, code);
//   http.end();
//   client.stop();
// }

// /*********** SENSOR ERROR CHECK ***********/
// void checkSensorError() {
//   getWeight();
//   bool hxError = (hxNotReadyCount >= 6 || (millis() - lastHX711OkTime > 5000));
//   systemError  = (hxError || testSensorError || barnError || dhtError || pumpError || foodEmptyAlert);

//   if (systemError) {
//     digitalWrite(LED_GREEN, LOW);
//     digitalWrite(LED_RED, HIGH);
//     digitalWrite(PUMP_PIN, LOW);
//     myServo.write(SERVO_CLOSE);

//     if (hxError && !hxOfflineSet) {
//       Serial.println("HX711 error - setting weight device offline");
//       setDeviceOffline(WEIGHT_DEVICE_ID);
//       hxOfflineSet = true;
//     }
//     if (dhtError && !dhtOfflineSet) {
//       Serial.println("DHT error - setting temp device offline");
//       setDeviceOffline(TEMP_DEVICE_ID);
//       dhtOfflineSet = true;
//     }
//     if (pumpError && !pumpOfflineSet) {
//       Serial.println("Pump error - setting water device offline");
//       setDeviceOffline(WATER_DEVICE_ID);
//       pumpOfflineSet = true;
//     }
//   } else {
//     digitalWrite(LED_GREEN, HIGH);
//     digitalWrite(LED_RED, LOW);

//     if (!hxError) {
//       if (hxOfflineSet && !hxOnlineSet) {
//         Serial.println("HX711 recovered - setting weight device online");
//         setDeviceOnline(WEIGHT_DEVICE_ID);
//         hxOnlineSet = true;
//         hxOfflineSet = false;  // Only reset after successful online call
//       }
//     }
//     if (!dhtError) {
//       if (dhtOfflineSet && !dhtOnlineSet) {
//         Serial.println("DHT recovered - setting temp device online");
//         setDeviceOnline(TEMP_DEVICE_ID);
//         dhtOnlineSet = true;
//         dhtOfflineSet = false;  // Only reset after successful online call
//       }
//     }
//     if (!pumpError) {
//       if (pumpOfflineSet && !pumpOnlineSet) {
//         Serial.println("Pump recovered - setting water device online");
//         setDeviceOnline(WATER_DEVICE_ID);
//         pumpOnlineSet = true;
//         pumpOfflineSet = false;  // Only reset after successful online call
//       }
//     }
//   }
// }

// /*********** UPDATE SENSORS ***********/
// void updateSensors() {
//   float weight = getWeight();
//   lastWeight = weight;
//   Serial.printf("Actual weight: %.1f g\n", weight);
// }

// /*********** ESP32-CAM CAPTURE ***********/
// void capturePhoto(int ruleId, int slotId) {
//   if (WiFi.status() != WL_CONNECTED) {
//     Serial.println("capturePhoto: WiFi not connected");
//     return;
//   }

//   String desc = "Barn" + String(MY_BARN_ID) + "_Rule" + String(ruleId) + "_Slot" + String(slotId);
//   String url  = String("http://") + ESP32_CAM_IP +
//                 "/capture?barnId=" + String(MY_BARN_ID) +
//                 "&description=" + desc;
//   Serial.print("Requesting capture: "); Serial.println(url);

//   for (int retry = 0; retry < 5; retry++) {
//     if (retry > 0) {
//       Serial.printf("Retry %d...\n", retry);
//       delay(2000);  // Longer delay between retries
//     }

//     WiFiClient client;
//     HTTPClient http;

//     if (!http.begin(client, url)) {
//       Serial.println("capturePhoto: http.begin failed");
//       client.stop();
//       continue;
//     }

//     http.setTimeout(30000);  // Increased timeout to 30s for upload
//     int code = http.GET();
//     Serial.printf("ESP32-CAM capture+upload: HTTP %d\n", code);
//     http.end();
//     client.stop();
//     client.flush();  // Ensure full cleanup

//     if (code == 200) {
//       Serial.println("Capture SUCCESS");
//       return;
//     } else if (code == -1) {
//       Serial.println("Connection failed, will retry");
//     } else {
//       Serial.printf("Unexpected code %d, not retrying\n", code);
//       return;
//     }
//   }

//   Serial.println("Capture FAILED after 5 retries - resetting camera");
//   resetCamera();
// }

// /*********** HELPERS ***********/
// bool hasValidTime() {
//   return (time(nullptr) > 100000);
// }

// /*********** SETUP ***********/
// void setup() {
//   delay(3000);
//   Serial.begin(115200);

//   pinMode(PUMP_PIN,  OUTPUT); digitalWrite(PUMP_PIN, LOW);
//   pinMode(LED_GREEN, OUTPUT);
//   pinMode(LED_RED,   OUTPUT);
//   pinMode(ULTRASONIC_TRIG, OUTPUT); digitalWrite(ULTRASONIC_TRIG, LOW);
//   pinMode(ULTRASONIC_ECHO, INPUT);

//   myServo.attach(SERVO_PIN);
//   myServo.write(SERVO_CLOSE);

//   scale.begin(HX_DT, HX_SCK);
//   scale.set_scale(calibration_factor);
//   delayHX711StartTime = millis();
//   delayHX711Active    = true;
//   while (delayHX711Active && millis() - delayHX711StartTime < 5000) {
//     yield();
//     delay(10);
//   }
//   delayHX711Active = false;
//   scale.tare();
//   lastHX711OkTime = millis();

//   dht.begin();

//   // Test ultrasonic thô - thêm vào cuối setup()
// // Serial.println("=== RAW ULTRASONIC TEST ===");
// // for (int i = 0; i < 20; i++) {
// //   digitalWrite(ULTRASONIC_TRIG, LOW);
// //   delayMicroseconds(4);
// //   digitalWrite(ULTRASONIC_TRIG, HIGH);
// //   delayMicroseconds(10);
// //   digitalWrite(ULTRASONIC_TRIG, LOW);
  
// //   long duration = pulseIn(ULTRASONIC_ECHO, HIGH, 50000);
// //   float dist = duration / 29.0f / 2.0f;  // distance = duration / 29 / 2
  
// //   Serial.printf("Raw #%02d: duration=%ld us | dist=%.2f cm\n", i, duration, dist);
// //   delay(200);
// // }
// // Serial.println("=== END TEST ===");

//   WiFi.begin(ssid, pass);
//   Serial.print("Connecting to WiFi");
//   unsigned long wifiStartTime = millis();
//   while (WiFi.status() != WL_CONNECTED && millis() - wifiStartTime < 30000) {
//     delay(500);
//     Serial.print(".");
//     yield();
//   }
//   if (WiFi.status() == WL_CONNECTED) {
//     Serial.println(" connected!");
//     Serial.print("IP: "); Serial.println(WiFi.localIP());

//     // Start UDP listening for ESP32-CAM broadcasts
//     udp.begin(UDP_PORT);
//     Serial.printf("UDP listening on port %d for ESP32-CAM broadcasts\n", UDP_PORT);
//     Serial.println("Waiting for ESP32-CAM to broadcast its IP...");
//   } else {
//     Serial.println(" WiFi connection timeout!");
//   }

//   configTime(7 * 3600, 0, "pool.ntp.org", "time.nist.gov");
//   Serial.print("Waiting for NTP sync");
//   unsigned long ntpStartTime = millis();
//   while (!hasValidTime() && millis() - ntpStartTime < 30000) {
//     delay(500);
//     Serial.print(".");
//     yield();
//   }
//   if (hasValidTime()) {
//     Serial.println(" done!");
//   } else {
//     Serial.println(" NTP sync timeout!");
//   }

//   if (!resolveAndValidateBarnId()) {
//     Serial.println("Barn validation failed — retrying every 10s");
//     timerValidateBarn.attach(10, tickValidateBarn);
//   } else {
//     startNormalOperation();
//   }
// }

// /*********** LOOP ***********/
// void loop() {
//   checkUDPBroadcast();  // Listen for ESP32-CAM UDP broadcasts

//   if (doValidateBarn) {
//     doValidateBarn = false;
//     Serial.println("Retrying barn validation...");
//     if (resolveAndValidateBarnId()) {
//       Serial.println("Barn validation recovered! Starting system...");
//       timerValidateBarn.detach();
//       barnError   = false;
//       systemError = false;
//       digitalWrite(LED_RED, LOW);
//       startNormalOperation();
//     } else {
//       Serial.println("Barn validation still failing...");
//     }
//   }

//   if (doUpdateSensors)     { doUpdateSensors = false;     updateSensors(); }
//   if (doCheckWater)        { doCheckWater = false;        checkWater(); }
//   if (doCheckSensorError)  { doCheckSensorError = false;  checkSensorError(); }
//   if (doReadClimate)       { doReadClimate = false;       readClimate(); }
//   if (doCheckFeedSchedule) { doCheckFeedSchedule = false; checkFeedSchedule(); }
//   if (doFetchSchedule)     { doFetchSchedule = false;     fetchSchedule(); }
//   if (doSendSensorData)    { doSendSensorData = false;    sendSensorDataBatch(); }

//   if (manualPumpRunning) {
//     int percent = readWaterLevel();
//     if (percent >= 40) {
//       digitalWrite(PUMP_PIN, LOW);
//       manualPumpRunning = false;
//     }
//   }

//   // Kiểm tra cân nặng 2 phút sau khi cho ăn
//   if (checkFoodAfterFeed && millis() - lastFeedEndTime >= FOOD_CHECK_DELAY) {
//     checkFoodAfterFeed = false;
//     float weightCheck = getWeight();
//     Serial.printf("Food check after 2min: weight = %.1fg\n", weightCheck);
//     if (weightCheck <= 0) {
//       foodEmptyAlert = true;
//       sendAlert(WEIGHT_DEVICE_ID, "FOOD",
//                 "Weight reads 0 after 2 minutes of feeding - check sensor or food supply", "high");
//     } else {
//       foodEmptyAlert = false;
//       Serial.printf("Food OK after 2min: %.1fg\n", weightCheck);
//     }
//   }
// }
/*********** NETWORK ***********/
#define SERVO_OPEN  30
#define SERVO_CLOSE 150

#include <ESP8266WiFi.h>
#include <ESP8266HTTPClient.h>
#include <WiFiClientSecure.h>
#include <Servo.h>
#include "HX711.h"
#include <time.h>
#include "DHT.h"
#include <ArduinoJson.h>
#include <Ticker.h>
#include <WiFiUdp.h>

/*********** API CONFIGURATION ***********/
const char* API_BASE         = "https://autofeedapi-gbgkhge5dpehhccy.eastasia-01.azurewebsites.net";
#define EP_BARN_METRICS      "/api/Barn/metrics"
#define EP_BARN_ALL_METRICS  "/api/Barn/all-metrics"
#define EP_DATA_IOT          "/api/DataIoT"
#define EP_FEEDING_RULE_BARN "/api/FeedingRule/barn/"
#define EP_IOT_DEVICE_BARN   "/api/IoTDevice/%d/barn"
#define EP_BARN_FOOD         "/api/Barn/food"
#define EP_BARN_WATER        "/api/Barn/water"
#define EP_ERROR_IOT         "/api/ErrorIoT"
#define EP_BARN_IMAGE        "/api/BarnImage/"
#define EP_IOT_DEVICE_OFFLINE "/api/IoTDevice/%d/offline"
#define EP_IOT_DEVICE_ONLINE  "/api/IoTDevice/%d/online"

/*********** ESP32-CAM CONFIGURATION ***********/
String ESP32_CAM_IP = "";  // Will be received via UDP broadcast
WiFiUDP udp;
const unsigned int UDP_PORT = 4210;

int MY_BARN_ID = -1;

const int TEMP_DEVICE_ID   = 1;
const int HUMID_DEVICE_ID  = 1;
const int WEIGHT_DEVICE_ID = 2;
const int WATER_DEVICE_ID  = 3; 

const int ALL_DEVICE_IDS[] = { TEMP_DEVICE_ID, WEIGHT_DEVICE_ID, WATER_DEVICE_ID };
const int DEVICE_ID_COUNT  = 3;

/*********** PIN DEFINITIONS ***********/
#define SERVO_PIN         D7
#define PUMP_PIN          D1
#define ULTRASONIC_TRIG   D0
#define ULTRASONIC_ECHO   D8
// #define WATER_SENSOR_PIN  A0  // Comment - using ultrasonic instead
#define HX_DT             D5
#define HX_SCK            D6
#define LED_GREEN         D2
#define LED_RED           D3
#define DHTPIN            D4
#define DHTTYPE           DHT11

/*********** ULTRASONIC CALIBRATION ***********/
// !! ĐO THỰC TẾ VÀ ĐIỀU CHỈNH 2 GIÁ TRỊ NÀY !!
// Bật Serial Monitor, quan sát dòng "DEBUG: median=X.XX cm"
// Khi bể RỖng hoàn toàn  → gán số đo vào MAX_WATER_DISTANCE
// Khi bể ĐẦY hoàn toàn   → gán số đo vào MIN_WATER_DISTANCE
#define MAX_WATER_DISTANCE  16.0f   // cm: khoảng cách sensor → đáy bể (bể rỗng)
#define MIN_WATER_DISTANCE  10.0f   // cm: khoảng cách sensor → mặt nước đầy
#define SENSOR_SAMPLES      3      // Số lần đo lấy median mỗi chu kỳ

/*********** OBJECTS ***********/
Servo myServo;
HX711 scale;
DHT dht(DHTPIN, DHTTYPE);

/*********** TICKERS ***********/
Ticker timerUpdateSensors;
Ticker timerCheckWater;
Ticker timerCheckSensorError;
Ticker timerReadClimate;
Ticker timerCheckFeedSchedule;
Ticker timerFetchSchedule;
Ticker timerValidateBarn;
Ticker timerPumpOff;
Ticker timerSendSensorData;

/*********** TICKER FLAGS ***********/
volatile bool doUpdateSensors     = false;
volatile bool doCheckWater        = false;
volatile bool doCheckSensorError  = false;
volatile bool doReadClimate       = false;
volatile bool doCheckFeedSchedule = false;
volatile bool doFetchSchedule     = false;
volatile bool doValidateBarn      = false;
volatile bool doSendSensorData    = false;

/*********** TICKER CALLBACKS ***********/
void tickUpdateSensors()     { doUpdateSensors = true; }
void tickCheckWater()        { doCheckWater = true; }
void tickCheckSensorError()  { doCheckSensorError = true; }
void tickReadClimate()       { doReadClimate = true; }
void tickCheckFeedSchedule() { doCheckFeedSchedule = true; }
void tickFetchSchedule()     { doFetchSchedule = true; }
void tickValidateBarn()      { doValidateBarn = true; }
void tickSendSensorData()    { doSendSensorData = true; }

/*********** GLOBAL VARIABLES ***********/
bool manualPumpRunning = false;
bool systemError       = false;
bool testSensorError   = false;
bool barnError         = false;
bool feedingInProgress = false;
bool hxOfflineSet      = false;
bool dhtOfflineSet     = false;
bool pumpOfflineSet    = false;
bool hxOnlineSet       = false;
bool dhtOnlineSet      = false;
bool pumpOnlineSet     = false;
bool normalOperationStarted = false;
bool pumpJustFinished  = false;
unsigned long lastHX711OkTime = 0;
int hxNotReadyCount    = 0;

char ssid[] = "LAPTOP-GUCKS";
char pass[] = "Dava3577@";

// char ssid[] = "DucVietAnh";
// char pass[] = "haianhem0305";

float calibration_factor = -7050;
int waterToday   = 0;
float lastWeight = 0;
bool autoMode    = true;
int manualFoodAmount = 7;
float FOOD_TOLERANCE = 0.7;
float foodToday  = 0;

/*********** SENSOR DATA STORAGE (FOR BATCH SENDING) ***********/
float lastTemp      = 0;
float lastHumidity  = 0;
int lastWaterLevel  = 0;

/*********** LAST SENT VALUES (FOR CHANGE DETECTION) ***********/
float lastSentWeight    = -1;
int lastSentWaterLevel  = -1;
float lastSentTemp      = -999;
float lastSentHumidity  = -999;

/*********** ALERT VARIABLES ***********/
int dhtFailCount              = 0;
bool dhtError                 = false;
bool pumpError                = false;
unsigned long pumpOnStartTime = 0;
#define PUMP_ALERT_TIMEOUT    30000   // 30s pump ON without water rising
#define AUTO_PUMP_DURATION     10000  // 10s auto pump duration
#define DHT_FAIL_THRESHOLD    2       // 2 consecutive failures (~30s)
bool checkFoodAfterFeed       = false;
unsigned long lastFeedEndTime = 0;
#define FOOD_CHECK_DELAY      120000  // 2 minutes
bool foodEmptyAlert           = false;

/*********** NON-BLOCKING TIMING VARIABLES ***********/
unsigned long delayHX711StartTime    = 0;
unsigned long delayRetryStartTime    = 0;
unsigned long delayServoStartTime    = 0;
unsigned long delayFeedLoopStartTime = 0;
bool delayHX711Active = false;
bool delayRetryActive = false;
bool delayServoActive = false;

/*********** SCHEDULE VARIABLES ***********/
#define MAX_SLOTS 10
int feedHours[MAX_SLOTS]     = {};
int feedMinutes[MAX_SLOTS]   = {};
float feedAmounts[MAX_SLOTS] = {};
int feedRuleIds[MAX_SLOTS]   = {};
int feedSlotIds[MAX_SLOTS]   = {};
bool fedToday[MAX_SLOTS]     = {};
int feedSlotCount             = 0;
int lastDay                   = -1;
int lastFeedMinute            = -1;
bool scheduleActive           = false;

/*********** FORWARD DECLARATIONS ***********/
bool hasValidTime();
void feedBySchedule(int ruleId, int slotId);
void fetchSchedule();
void startNormalOperation();
void restoreFedToday();
void sendAlert(int deviceId, const char* alertType, const char* message, const char* severity);
void capturePhoto(int ruleId, int slotId);
void tickPumpOff();
int readWaterLevel();
void sendWaterData(int percent);
void sendWeightData(float weight);
void sendClimateData(float temp, float humidity);
void sendSensorDataBatch();
void setDeviceOffline(int deviceId);
void checkUDPBroadcast();
void resetCamera();

void tickPumpOff() {
  digitalWrite(PUMP_PIN, LOW);
  pumpOnStartTime = 0;
  pumpError = false;
  waterToday++;
  Serial.println("AUTO: Pump OFF (water >= 60%)");
}

/*********** RESET ESP32-CAM ***********/
void resetCamera() {
  if (ESP32_CAM_IP == "") {
    Serial.println("resetCamera: No camera IP known, skipping reset");
    return;
  }

  Serial.printf("Resetting ESP32-CAM at %s...\n", ESP32_CAM_IP.c_str());

  WiFiClient client;
  HTTPClient http;
  String url = String("http://") + ESP32_CAM_IP + "/reset";

  if (!http.begin(client, url)) {
    Serial.println("resetCamera: http.begin failed");
    return;
  }

  http.setTimeout(5000);
  int code = http.GET();
  Serial.printf("resetCamera: HTTP %d\n", code);
  http.end();
  client.stop();
}

/*********** UDP BROADCAST LISTENING ***********/
void checkUDPBroadcast() {
  int packetSize = udp.parsePacket();
  if (packetSize) {
    char packet[255];
    int len = udp.read(packet, 255);
    if (len > 0) packet[len] = '\0';

    String message = String(packet);
    Serial.printf("UDP received: %s\n", message.c_str());

    // Check if this is ESP32-CAM broadcast
    if (message.startsWith("ESP32CAM:")) {
      String ip = message.substring(9);  // Remove "ESP32CAM:" prefix
      Serial.printf("Received ESP32-CAM IP via UDP: %s\n", ip.c_str());

      ESP32_CAM_IP = ip;
      Serial.printf("ESP32-CAM IP updated via UDP: %s\n", ESP32_CAM_IP.c_str());
    }
  }
}

/*********** GET BARN ID FOR DEVICE ***********/
int getBarnIdForDevice(int deviceId) {
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("getBarnIdForDevice: WiFi not connected");
    return -1;
  }

  WiFiClientSecure client;
  client.setInsecure();
  client.setBufferSizes(1024, 1024);
  HTTPClient http;
  char path[64];
  snprintf(path, sizeof(path), EP_IOT_DEVICE_BARN, deviceId);
  String url = String(API_BASE) + path;
  Serial.print("getBarnIdForDevice URL: "); Serial.println(url);

  if (!http.begin(client, url)) {
    Serial.println("getBarnIdForDevice: http.begin failed");
    return -1;
  }

  http.setTimeout(10000);
  int code = http.GET();
  if (code != 200) {
    Serial.printf("getBarnIdForDevice: deviceId=%d failed, HTTP %d\n", deviceId, code);
    http.end();
    return -1;
  }

  String payload = http.getString();
  http.end();
  client.stop();

  DynamicJsonDocument doc(1024);
  DeserializationError err = deserializeJson(doc, payload);
  if (err) {
    Serial.printf("getBarnIdForDevice: JSON parse error: %s\n", err.c_str());
    return -1;
  }

  if (!doc["status"].as<bool>()) {
    Serial.println("getBarnIdForDevice: API returned status=false");
    return -1;
  }

  int barnId = doc["data"]["barnId"].as<int>();
  Serial.printf("getBarnIdForDevice: deviceId=%d -> barnId=%d\n", deviceId, barnId);
  return barnId;
}

/*********** RESOLVE & VALIDATE BARN ID ***********/
bool resolveAndValidateBarnId() {
  Serial.println("=== Resolving barn ID from all devices ===");
  int resolvedBarnId = -1;

  for (int i = 0; i < DEVICE_ID_COUNT; i++) {
    int deviceId = ALL_DEVICE_IDS[i];
    int barnId = getBarnIdForDevice(deviceId);

    if (barnId == -1) {
      Serial.printf("  Device %d: FAILED to get barnId\n", deviceId);
      barnError   = true;
      systemError = true;
      digitalWrite(LED_GREEN, LOW);
      digitalWrite(LED_RED, HIGH);
      return false;
    }

    if (resolvedBarnId == -1) {
      resolvedBarnId = barnId;
      Serial.printf("  Device %d: barnId=%d (reference)\n", deviceId, barnId);
    } else if (barnId != resolvedBarnId) {
      Serial.printf("  Device %d: barnId=%d MISMATCH (expected %d)!\n",
                    deviceId, barnId, resolvedBarnId);
      barnError   = true;
      systemError = true;
      digitalWrite(LED_GREEN, LOW);
      digitalWrite(LED_RED, HIGH);
      return false;
    } else {
      Serial.printf("  Device %d: barnId=%d (OK)\n", deviceId, barnId);
    }
  }

  MY_BARN_ID = resolvedBarnId;
  barnError  = false;
  Serial.printf("=== Barn ID resolved: %d ===\n", MY_BARN_ID);
  return true;
}

/*********** START NORMAL OPERATION ***********/
void startNormalOperation() {
  if (normalOperationStarted) {
    Serial.println("Normal operation already started - skipping re-initialization");
    return;
  }

  fetchSchedule();
  restoreFedToday();

  timerUpdateSensors.attach(2,      tickUpdateSensors);
  timerCheckWater.attach(1,         tickCheckWater);
  timerCheckSensorError.attach(5,   tickCheckSensorError);
  timerReadClimate.attach(2,        tickReadClimate);
  timerCheckFeedSchedule.attach(20, tickCheckFeedSchedule);
  timerFetchSchedule.attach(60,     tickFetchSchedule);
  timerSendSensorData.attach(5,     tickSendSensorData);

  normalOperationStarted = true;
  Serial.println("Normal operation started");
}

/*********** RESTORE FED TODAY ON BOOT ***********/
void restoreFedToday() {
  if (!hasValidTime() || feedSlotCount == 0) return;

  time_t now = time(nullptr);
  struct tm* t = localtime(&now);
  int currentHour        = t->tm_hour;
  int currentMinute      = t->tm_min;
  int currentDay         = t->tm_mday;
  int currentTotalMinute = currentHour * 60 + currentMinute;

  lastDay = currentDay;

  for (int i = 0; i < feedSlotCount; i++) {
    int slotTotalMinute = feedHours[i] * 60 + feedMinutes[i];
    if (currentTotalMinute > slotTotalMinute) {
      fedToday[i] = true;
      Serial.printf("Slot %d (%02d:%02d) already passed — skipping\n",
        i, feedHours[i], feedMinutes[i]);
    } else {
      fedToday[i] = false;
      Serial.printf("Slot %d (%02d:%02d) still upcoming\n",
        i, feedHours[i], feedMinutes[i]);
    }
  }
}

/*********** FETCH SCHEDULE ***********/
void fetchSchedule() {
  if (MY_BARN_ID == -1) {
    Serial.println("fetchSchedule: barnId not resolved yet, skipping");
    return;
  }
  if (WiFi.status() != WL_CONNECTED) return;

  // Skip if pump is running to avoid blocking pump operation
  if (digitalRead(PUMP_PIN) == HIGH) {
    Serial.println("fetchSchedule: pump running, skipping");
    return;
  }

  WiFiClientSecure client;
  client.setInsecure();
  client.setBufferSizes(1024, 1024);
  HTTPClient http;
  String url = String(API_BASE) + EP_FEEDING_RULE_BARN + String(MY_BARN_ID);
  Serial.print("fetchSchedule URL: "); Serial.println(url);

  if (!http.begin(client, url)) {
    Serial.println("fetchSchedule: http.begin failed");
    return;
  }

  http.setTimeout(3000);
  int code = http.GET();
  if (code != 200) {
    Serial.print("fetchSchedule failed. Code: "); Serial.println(code);
    http.end();
    client.stop();
    return;
  }

  String payload = http.getString();
  http.end();
  client.stop();

  DynamicJsonDocument doc(8192);
  DeserializationError err = deserializeJson(doc, payload);
  if (err) {
    Serial.print("JSON parse error: "); Serial.println(err.c_str());
    return;
  }

  time_t now = time(nullptr);
  struct tm* tmNow = localtime(&now);
  int todayYear  = tmNow->tm_year + 1900;
  int todayMonth = tmNow->tm_mon + 1;
  int todayDay   = tmNow->tm_mday;
  int todayInt   = todayYear * 10000 + todayMonth * 100 + todayDay;

  feedSlotCount  = 0;
  scheduleActive = false;

  JsonArray rules = doc.as<JsonArray>();
  for (JsonObject rule : rules) {
    String ruleStatus = rule["status"].as<String>();
    if (ruleStatus != "active") {
      Serial.printf("Rule %d skipped (status: %s)\n",
        rule["ruleId"].as<int>(), ruleStatus.c_str());
      continue;
    }

    String startDate = rule["startDate"].as<String>();
    String endDate   = rule["endDate"].as<String>();
    int startInt = startDate.substring(0,4).toInt() * 10000
                 + startDate.substring(5,7).toInt() * 100
                 + startDate.substring(8,10).toInt();
    int endInt   = endDate.substring(0,4).toInt() * 10000
                 + endDate.substring(5,7).toInt() * 100
                 + endDate.substring(8,10).toInt();

    if (todayInt < startInt || todayInt > endInt) {
      Serial.printf("Rule %d skipped (out of date range)\n", rule["ruleId"].as<int>());
      continue;
    }

    scheduleActive = true;
    Serial.printf("Rule %d active\n", rule["ruleId"].as<int>());

    JsonArray details = rule["details"].as<JsonArray>();
    int slotNum = 1;
    for (JsonObject slot : details) {
      if (feedSlotCount >= MAX_SLOTS) break;
      if (!slot["status"].as<bool>()) { slotNum++; continue; }
      feedHours[feedSlotCount]   = slot["feedHour"].as<int>();
      feedMinutes[feedSlotCount] = slot["feedMinute"].as<int>();
      feedAmounts[feedSlotCount] = slot["amount"].as<float>();
      feedRuleIds[feedSlotCount] = rule["ruleId"].as<int>();
      feedSlotIds[feedSlotCount] = slotNum;
      feedSlotCount++;
      slotNum++;
    }
  }

  if (!scheduleActive) {
    Serial.println("No active rules found for today");
    feedSlotCount = 0;
    return;
  }

  Serial.print("Schedule fetched. Active slots: "); Serial.println(feedSlotCount);
  for (int i = 0; i < feedSlotCount; i++) {
    Serial.printf("  Slot %d: %02d:%02d — %.1fg\n",
      i, feedHours[i], feedMinutes[i], feedAmounts[i]);
  }

  restoreFedToday();
}

/*********** CHECK FEED SCHEDULE ***********/
void checkFeedSchedule() {
  if (!scheduleActive || feedSlotCount == 0) return;
  if (!hasValidTime()) return;
  if (feedingInProgress) return;

  time_t now = time(nullptr);
  struct tm* t = localtime(&now);
  int currentHour        = t->tm_hour;
  int currentMinute      = t->tm_min;
  int currentDay         = t->tm_mday;
  int currentTotalMinute = currentHour * 60 + currentMinute;

  if (currentDay != lastDay) {
    for (int i = 0; i < MAX_SLOTS; i++) fedToday[i] = false;
    lastDay        = currentDay;
    lastFeedMinute = -1;
    foodToday      = 0;
    Serial.println("New day — feed flags reset");
  }

  if (currentTotalMinute == lastFeedMinute) {
    if (feedingInProgress) feedingInProgress = false;
    return;
  }

  for (int i = 0; i < feedSlotCount; i++) {
    int slotTotalMinute = feedHours[i] * 60 + feedMinutes[i];
    if (!fedToday[i] &&
        currentTotalMinute >= slotTotalMinute &&
        lastFeedMinute < slotTotalMinute) {
      Serial.printf("Triggering slot %d: %02d:%02d — %.1fg\n",
        i, feedHours[i], feedMinutes[i], feedAmounts[i]);
      manualFoodAmount  = (int)feedAmounts[i];
      feedingInProgress = true;
      feedBySchedule(feedRuleIds[i], feedSlotIds[i]);
      feedingInProgress = false;  // Reset flag after feeding completes
      fedToday[i]    = true;
      lastFeedMinute = currentTotalMinute;
      break;  // Only trigger one slot per check to avoid rapid multiple feeds
    }
  }
}

/*********** SEND ALERT ***********/
void sendAlert(int deviceId, const char* alertType, const char* message, const char* severity) {
  Serial.printf("!!! ALERT [%s][%s]: %s !!!\n", alertType, severity, message);
  digitalWrite(LED_RED, HIGH);

  if (WiFi.status() == WL_CONNECTED && MY_BARN_ID != -1) {
    WiFiClientSecure client;
    client.setInsecure();
    client.setBufferSizes(1024, 1024);
    HTTPClient http;
    String url = String(API_BASE) + EP_ERROR_IOT;
    if (http.begin(client, url)) {
      http.addHeader("Content-Type", "application/json");
      http.setTimeout(2000);
      String payload = "{\"deviceId\":" + String(deviceId) +
                       ",\"barnId\":" + String(MY_BARN_ID) +
                       ",\"errorMessage\":\"" + String(message) +
                       "\",\"severity\":\"" + String(severity) + "\"}";
      int code = http.POST(payload);
      Serial.printf("POST ErrorIoT [%s]: %d\n", alertType, code);
      http.end(); client.stop();
    }
  }
}

/*********** READ CLIMATE ***********/
void readClimate() {
  float h = dht.readHumidity();
  float t = dht.readTemperature();

  if (isnan(h) || isnan(t)) {
    dhtFailCount++;
    Serial.printf("Error: Cannot read from DHT11! (fail count: %d)\n", dhtFailCount);
    if (dhtFailCount >= DHT_FAIL_THRESHOLD && !dhtError) {
      dhtError = true;
      sendAlert(TEMP_DEVICE_ID, "DHT11", "Temperature/humidity sensor failed to read values", "high");
    }
    return;
  }

  if (dhtError) {
    dhtError = false;
    Serial.println("DHT11 sensor recovered");
  }
  dhtFailCount = 0;

  lastTemp     = t;
  lastHumidity = h;
  Serial.printf("--- CLIMATE --- Temp: %.1fC | Humidity: %.1f%%\n", t, h);
}

/*********** WEIGHT & FEEDING ***********/
float getWeight() {
  if (!scale.is_ready()) {
    hxNotReadyCount++;
    return lastWeight;
  }
  hxNotReadyCount = 0;
  lastHX711OkTime = millis();
  float weight = scale.get_units(5);
  if (weight < 0) weight = 0;
  lastWeight = weight;
  return weight;
}

void feedBySchedule(int ruleId, int slotId) {
  if (systemError) {
    Serial.println("BLOCKED: SENSOR ERROR -> FEED STOP");
    myServo.write(SERVO_CLOSE);
    return;
  }

  float currentWeight = getWeight();
  float target = currentWeight + manualFoodAmount;
  Serial.printf("feedBySchedule: current=%.1fg, adding=%.1fg, target=%.1fg\n",
    currentWeight, (float)manualFoodAmount, target);

  myServo.write(SERVO_OPEN);
  int safeCount = 0;
  while (true) {
    if (systemError) break;
    if (getWeight() >= target - FOOD_TOLERANCE) break;
    delayFeedLoopStartTime = millis();
    while (millis() - delayFeedLoopStartTime < 10) {
      yield();
    }
    if (++safeCount > 500) break;
  }
  myServo.write(SERVO_CLOSE);
  delayServoStartTime = millis();
  delayServoActive = true;
  while (delayServoActive && millis() - delayServoStartTime < 1500) {
    yield();
    delay(10);
  }
  delayServoActive = false;
  capturePhoto(ruleId, slotId);

  float finalWeight = getWeight();
  float added = finalWeight - currentWeight;
  if (added > 0) {
    foodToday += added;
    Serial.printf("Added %.1fg, total today: %.1fg\n", added, foodToday);
  }

  if (WiFi.status() == WL_CONNECTED) {
    { // PATCH barn food amount
      WiFiClientSecure client;
      client.setInsecure();
      client.setBufferSizes(1024, 1024);
      HTTPClient http;
      String url = String(API_BASE) + EP_BARN_FOOD;
      if (http.begin(client, url)) {
        http.addHeader("Content-Type", "application/json");
        http.setTimeout(2000);
        String payload = "{\"barnId\":" + String(MY_BARN_ID) +
                         ",\"foodAmount\":" + String(finalWeight) + "}";
        int code = http.sendRequest("PATCH", payload);
        Serial.print("PATCH Barn food: "); Serial.println(code);
        http.end(); client.stop();
      }
    }
    { // POST DataIoT weight after feeding
      WiFiClientSecure client;
      client.setInsecure();
      client.setBufferSizes(1024, 1024);
      HTTPClient http;
      String url = String(API_BASE) + EP_DATA_IOT;
      if (http.begin(client, url)) {
        http.addHeader("Content-Type", "application/json");
        http.setTimeout(2000);
        String payload = "{\"barnId\":" + String(MY_BARN_ID) +
                         ",\"deviceId\":" + String(WEIGHT_DEVICE_ID) +
                         ",\"value\":" + String(finalWeight) +
                         ",\"description\":\"food weight after feeding\"}";
        int code = http.POST(payload);
        Serial.print("POST DataIoT food weight: "); Serial.println(code);
        http.end(); client.stop();
      }
    }
    { // POST DataIoT food today
      WiFiClientSecure client;
      client.setInsecure();
      client.setBufferSizes(1024, 1024);
      HTTPClient http;
      String url = String(API_BASE) + EP_DATA_IOT;
      if (http.begin(client, url)) {
        http.addHeader("Content-Type", "application/json");
        http.setTimeout(2000);
        String payload = "{\"barnId\":" + String(MY_BARN_ID) +
                         ",\"deviceId\":" + String(WEIGHT_DEVICE_ID) +
                         ",\"value\":" + String(foodToday) +
                         ",\"description\":\"food today\"}";
        int code = http.POST(payload);
        Serial.print("POST DataIoT food today: "); Serial.println(code);
        http.end(); client.stop();
      }
    }
  }

  checkFoodAfterFeed = true;
  lastFeedEndTime    = millis();
  foodEmptyAlert     = false;
  Serial.println("Food check scheduled in 2 minutes");
}

/*********** WATER LEVEL (ULTRASONIC) ***********/
int readWaterLevel() {
  float distances[SENSOR_SAMPLES];
  int validCount = 0;

  for (int i = 0; i < SENSOR_SAMPLES; i++) {
    // Tạo trigger pulse sạch
    digitalWrite(ULTRASONIC_TRIG, LOW);
    delayMicroseconds(4);
    digitalWrite(ULTRASONIC_TRIG, HIGH);
    delayMicroseconds(10);
    digitalWrite(ULTRASONIC_TRIG, LOW);

    yield();  // Tránh watchdog reset
    long duration = pulseIn(ULTRASONIC_ECHO, HIGH, 30000);  // Timeout 30ms

    // Bỏ qua nếu không nhận được echo
    if (duration == 0) {
      Serial.printf("  Sample %d: no echo (timeout)\n", i);
      delay(30);
      continue;
    }

    float d = (float)duration / 29.0f / 2.0f;  // distance = duration / 29 / 2

    // Chỉ chấp nhận giá trị trong khoảng hợp lệ
    // Cho phép dưới MIN một chút và trên MAX một chút để tránh mất mẫu
    if (d >= (MIN_WATER_DISTANCE - 0.5f) && d <= (MAX_WATER_DISTANCE + 1.0f)) {
      distances[validCount++] = d;
      Serial.printf("  Sample %d: %.2f cm (valid)\n", i, d);
    } else {
      Serial.printf("  Sample %d: %.2f cm (out of range, skipped)\n", i, d);
    }

    delay(30);  // HC-SR04 cần tối thiểu 30ms giữa 2 lần đo
  }

  // Không có mẫu hợp lệ → giữ nguyên giá trị cũ
  if (validCount == 0) {
    Serial.println("WARN: No valid ultrasonic readings — keeping last value");
    return lastWaterLevel;
  }

  // Sắp xếp tăng dần để lấy median (loại bỏ nhiễu tốt hơn trung bình)
  for (int i = 0; i < validCount - 1; i++) {
    for (int j = i + 1; j < validCount; j++) {
      if (distances[i] > distances[j]) {
        float tmp    = distances[i];
        distances[i] = distances[j];
        distances[j] = tmp;
      }
    }
  }
  float median = distances[validCount / 2];

  Serial.printf("DEBUG: median=%.2f cm (%d/%d samples valid)\n",
                median, validCount, SENSOR_SAMPLES);

  // Clamp median vào khoảng calibration
  if (median < MIN_WATER_DISTANCE) median = MIN_WATER_DISTANCE;
  if (median > MAX_WATER_DISTANCE) median = MAX_WATER_DISTANCE;

  // Tính phần trăm:
  // distance nhỏ (gần sensor) = mặt nước cao = % cao
  // distance lớn (xa sensor)  = mặt nước thấp = % thấp
  int percent = (int)(
    (MAX_WATER_DISTANCE - median) /
    (MAX_WATER_DISTANCE - MIN_WATER_DISTANCE) * 100.0f
  );
  percent = constrain(percent, 0, 100);

  lastWaterLevel = percent;
  Serial.printf("Water level: %d%%\n", percent);
  return percent;
}

void sendWaterData(int percent) {
  if (WiFi.status() != WL_CONNECTED) return;

  WiFiClientSecure client;
  client.setInsecure();
  client.setBufferSizes(1024, 1024);
  HTTPClient http;
  String url = String(API_BASE) + EP_BARN_WATER;
  if (http.begin(client, url)) {
    http.addHeader("Content-Type", "application/json");
    http.setTimeout(2000);
    String payload = "{\"barnId\":" + String(MY_BARN_ID) +
                     ",\"waterAmount\":" + String(percent) + "}";
    int code = http.sendRequest("PATCH", payload);
    Serial.print("PATCH Barn water: "); Serial.println(code);
    http.end(); client.stop();
  }
}

void checkWater() {
  int percent = readWaterLevel();

  if (autoMode && !systemError) {
    // Bật bơm khi nước < 20%
    if (percent < 20 && digitalRead(PUMP_PIN) == LOW) {
      digitalWrite(PUMP_PIN, HIGH);
      pumpOnStartTime = millis();
      pumpError = false;
      pumpJustFinished = false;
      Serial.println("AUTO: Pump ON (water < 20%)");
    }
    
    // Tắt bơm khi nước >= 60%
    if (percent >= 60 && digitalRead(PUMP_PIN) == HIGH) {
      digitalWrite(PUMP_PIN, LOW);
      pumpOnStartTime = 0;
      waterToday++;
      pumpJustFinished = true;
      Serial.println("AUTO: Pump OFF (water >= 60%)");
    }
  }

  // Phát hiện bơm lỗi: chạy >30s mà nước vẫn <= 15%
  if (digitalRead(PUMP_PIN) == HIGH && pumpOnStartTime > 0 &&
      millis() - pumpOnStartTime > PUMP_ALERT_TIMEOUT &&
      percent <= 20 && !pumpError) {
    pumpError = true;
    sendAlert(WATER_DEVICE_ID, "PUMP",
              "Pump is running but water level not rising (<=15%)", "high");
  }

  // Nếu có lỗi hệ thống → tắt bơm ngay
  if (systemError) {
    digitalWrite(PUMP_PIN, LOW);
    pumpJustFinished = true;
  }
}

void sendWeightData(float weight) {
  if (WiFi.status() != WL_CONNECTED) return;

  WiFiClientSecure client;
  client.setInsecure();
  client.setBufferSizes(1024, 1024);
  HTTPClient http;
  String url = String(API_BASE) + EP_BARN_FOOD;
  if (http.begin(client, url)) {
    http.addHeader("Content-Type", "application/json");
    http.setTimeout(2000);
    String payload = "{\"barnId\":" + String(MY_BARN_ID) +
                     ",\"foodAmount\":" + String(weight) + "}";
    int code = http.sendRequest("PATCH", payload);
    Serial.print("PATCH Barn food: "); Serial.println(code);
    http.end(); client.stop();
  }
}

void sendClimateData(float temp, float humidity) {
  if (WiFi.status() != WL_CONNECTED) return;

  WiFiClientSecure client;
  client.setInsecure();
  client.setBufferSizes(1024, 1024);
  HTTPClient http;
  String url = String(API_BASE) + EP_BARN_METRICS;
  if (http.begin(client, url)) {
    http.addHeader("Content-Type", "application/json");
    http.setTimeout(2000);
    String payload = "{\"barnId\":" + String(MY_BARN_ID) +
                     ",\"temperature\":" + String(temp) +
                     ",\"humidity\":" + String(humidity) + "}";
    int code = http.sendRequest("PATCH", payload);
    Serial.print("PATCH Barn metrics: "); Serial.println(code);
    http.end(); client.stop();
  }
}

void sendAllMetrics(float food, float water, float temp, float humid) {
  if (WiFi.status() != WL_CONNECTED) return;

  WiFiClientSecure client;
  client.setInsecure();
  client.setBufferSizes(1024, 1024);
  HTTPClient http;
  String url = String(API_BASE) + EP_BARN_ALL_METRICS;
  if (http.begin(client, url)) {
    http.addHeader("Content-Type", "application/json");
    http.setTimeout(2000);
    String payload = "{\"barnId\":" + String(MY_BARN_ID) +
                     ",\"foodAmount\":" + String(food) +
                     ",\"waterAmount\":" + String(water) +
                     ",\"temperature\":" + String(temp) +
                     ",\"humidity\":" + String(humid) + "}";
    int code = http.sendRequest("PATCH", payload);
    Serial.print("PATCH Barn all-metrics: "); Serial.println(code);
    http.end(); client.stop();
  }
}

void sendSensorDataBatch() {
  // Skip sending if pump is currently running to avoid blocking
  if (digitalRead(PUMP_PIN) == HIGH) {
    Serial.println("--- Pump running, skipping sensor data send ---");
    return;
  }

  // Check if any value has changed since last send
  bool weightChanged = (abs(lastWeight - lastSentWeight) > 0.5);
  bool waterChanged = (lastWaterLevel != lastSentWaterLevel);
  bool tempChanged = (abs(lastTemp - lastSentTemp) > 0.5);
  bool humidityChanged = (abs(lastHumidity - lastSentHumidity) > 1.0);

  // Always send if pump just finished (to update water level after pumping)
  if (!pumpJustFinished && !weightChanged && !waterChanged && !tempChanged && !humidityChanged) {
    Serial.println("--- No data changed, skipping sensor data send ---");
    return;
  }

  Serial.println("--- Sending batch sensor data ---");
  sendAllMetrics(lastWeight, (float)lastWaterLevel, lastTemp, lastHumidity);

  // Update last sent values
  lastSentWeight = lastWeight;
  lastSentWaterLevel = lastWaterLevel;
  lastSentTemp = lastTemp;
  lastSentHumidity = lastHumidity;

  Serial.println("--- Batch sensor data sent ---");

  // Reset flag after sending data once after pump finishes
  if (pumpJustFinished) {
    pumpJustFinished = false;
  }
}

/*********** SET DEVICE OFFLINE ***********/
void setDeviceOffline(int deviceId) {
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("setDeviceOffline: WiFi not connected");
    return;
  }

  WiFiClientSecure client;
  client.setInsecure();
  client.setBufferSizes(1024, 1024);
  HTTPClient http;
  char path[64];
  snprintf(path, sizeof(path), EP_IOT_DEVICE_OFFLINE, deviceId);
  String url = String(API_BASE) + path;
  Serial.print("setDeviceOffline URL: "); Serial.println(url);

  if (!http.begin(client, url)) {
    Serial.println("setDeviceOffline: http.begin failed");
    return;
  }

  http.addHeader("Content-Type", "application/json");
  http.setTimeout(5000);
  int code = http.sendRequest("PATCH", "{}");
  Serial.printf("setDeviceOffline: deviceId=%d, HTTP %d\n", deviceId, code);
  http.end();
  client.stop();
}

void setDeviceOnline(int deviceId) {
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("setDeviceOnline: WiFi not connected");
    return;
  }

  WiFiClientSecure client;
  client.setInsecure();
  client.setBufferSizes(1024, 1024);
  HTTPClient http;
  char path[64];
  snprintf(path, sizeof(path), EP_IOT_DEVICE_ONLINE, deviceId);
  String url = String(API_BASE) + path;
  Serial.print("setDeviceOnline URL: "); Serial.println(url);

  if (!http.begin(client, url)) {
    Serial.println("setDeviceOnline: http.begin failed");
    return;
  }

  http.addHeader("Content-Type", "application/json");
  http.setTimeout(5000);
  int code = http.sendRequest("PATCH", "{}");
  Serial.printf("setDeviceOnline: deviceId=%d, HTTP %d\n", deviceId, code);
  http.end();
  client.stop();
}

/*********** SENSOR ERROR CHECK ***********/
void checkSensorError() {
  getWeight();
  bool hxError = (hxNotReadyCount >= 6 || (millis() - lastHX711OkTime > 5000));
  systemError  = (hxError || testSensorError || barnError || dhtError || pumpError || foodEmptyAlert);

  if (systemError) {
    digitalWrite(LED_GREEN, LOW);
    digitalWrite(LED_RED, HIGH);
    digitalWrite(PUMP_PIN, LOW);
    myServo.write(SERVO_CLOSE);

    if (hxError && !hxOfflineSet) {
      Serial.println("HX711 error - setting weight device offline");
      setDeviceOffline(WEIGHT_DEVICE_ID);
      hxOfflineSet = true;
    }
    if (dhtError && !dhtOfflineSet) {
      Serial.println("DHT error - setting temp device offline");
      setDeviceOffline(TEMP_DEVICE_ID);
      dhtOfflineSet = true;
    }
    if (pumpError && !pumpOfflineSet) {
      Serial.println("Pump error - setting water device offline");
      setDeviceOffline(WATER_DEVICE_ID);
      pumpOfflineSet = true;
    }
  } else {
    digitalWrite(LED_GREEN, HIGH);
    digitalWrite(LED_RED, LOW);

    if (!hxError) {
      if (hxOfflineSet && !hxOnlineSet) {
        Serial.println("HX711 recovered - setting weight device online");
        setDeviceOnline(WEIGHT_DEVICE_ID);
        hxOnlineSet = true;
        hxOfflineSet = false;  // Only reset after successful online call
      }
    }
    if (!dhtError) {
      if (dhtOfflineSet && !dhtOnlineSet) {
        Serial.println("DHT recovered - setting temp device online");
        setDeviceOnline(TEMP_DEVICE_ID);
        dhtOnlineSet = true;
        dhtOfflineSet = false;  // Only reset after successful online call
      }
    }
    if (!pumpError) {
      if (pumpOfflineSet && !pumpOnlineSet) {
        Serial.println("Pump recovered - setting water device online");
        setDeviceOnline(WATER_DEVICE_ID);
        pumpOnlineSet = true;
        pumpOfflineSet = false;  // Only reset after successful online call
      }
    }
  }
}

/*********** UPDATE SENSORS ***********/
void updateSensors() {
  float weight = getWeight();
  lastWeight = weight;
  Serial.printf("Actual weight: %.1f g\n", weight);
}

/*********** ESP32-CAM CAPTURE ***********/
void capturePhoto(int ruleId, int slotId) {
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("capturePhoto: WiFi not connected");
    return;
  }

  String desc = "Barn" + String(MY_BARN_ID) + "_Rule" + String(ruleId) + "_Slot" + String(slotId);
  String url  = String("http://") + ESP32_CAM_IP +
                "/capture?barnId=" + String(MY_BARN_ID) +
                "&description=" + desc;
  Serial.print("Requesting capture: "); Serial.println(url);

  for (int retry = 0; retry < 5; retry++) {
    if (retry > 0) {
      Serial.printf("Retry %d...\n", retry);
      delay(2000);  // Longer delay between retries
    }

    WiFiClient client;
    HTTPClient http;

    if (!http.begin(client, url)) {
      Serial.println("capturePhoto: http.begin failed");
      client.stop();
      continue;
    }

    http.setTimeout(30000);  // Increased timeout to 30s for upload
    int code = http.GET();
    Serial.printf("ESP32-CAM capture+upload: HTTP %d\n", code);
    http.end();
    client.stop();
    client.flush();  // Ensure full cleanup

    if (code == 200) {
      Serial.println("Capture SUCCESS");
      return;
    } else if (code == -1) {
      Serial.println("Connection failed, will retry");
    } else {
      Serial.printf("Unexpected code %d, not retrying\n", code);
      return;
    }
  }

  Serial.println("Capture FAILED after 5 retries - resetting camera");
  resetCamera();
}

/*********** HELPERS ***********/
bool hasValidTime() {
  return (time(nullptr) > 100000);
}

/*********** SETUP ***********/
void setup() {
  delay(3000);
  Serial.begin(115200);

  pinMode(PUMP_PIN,  OUTPUT); digitalWrite(PUMP_PIN, LOW);
  pinMode(LED_GREEN, OUTPUT);
  pinMode(LED_RED,   OUTPUT);
  pinMode(ULTRASONIC_TRIG, OUTPUT); digitalWrite(ULTRASONIC_TRIG, LOW);
  pinMode(ULTRASONIC_ECHO, INPUT);

  myServo.attach(SERVO_PIN);
  myServo.write(SERVO_CLOSE);

  scale.begin(HX_DT, HX_SCK);
  scale.set_scale(calibration_factor);
  delayHX711StartTime = millis();
  delayHX711Active    = true;
  while (delayHX711Active && millis() - delayHX711StartTime < 5000) {
    yield();
    delay(10);
  }
  delayHX711Active = false;
  scale.tare();
  lastHX711OkTime = millis();

  dht.begin();

  // Test ultrasonic thô - thêm vào cuối setup()
// Serial.println("=== RAW ULTRASONIC TEST ===");
// for (int i = 0; i < 20; i++) {
//   digitalWrite(ULTRASONIC_TRIG, LOW);
//   delayMicroseconds(4);
//   digitalWrite(ULTRASONIC_TRIG, HIGH);
//   delayMicroseconds(10);
//   digitalWrite(ULTRASONIC_TRIG, LOW);
  
//   long duration = pulseIn(ULTRASONIC_ECHO, HIGH, 50000);
//   float dist = duration / 29.0f / 2.0f;  // distance = duration / 29 / 2
  
//   Serial.printf("Raw #%02d: duration=%ld us | dist=%.2f cm\n", i, duration, dist);
//   delay(200);
// }
// Serial.println("=== END TEST ===");

  WiFi.begin(ssid, pass);
  Serial.print("Connecting to WiFi");
  unsigned long wifiStartTime = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - wifiStartTime < 30000) {
    delay(500);
    Serial.print(".");
    yield();
  }
  if (WiFi.status() == WL_CONNECTED) {
    Serial.println(" connected!");
    Serial.print("IP: "); Serial.println(WiFi.localIP());

    // Start UDP listening for ESP32-CAM broadcasts
    udp.begin(UDP_PORT);
    Serial.printf("UDP listening on port %d for ESP32-CAM broadcasts\n", UDP_PORT);
    Serial.println("Waiting for ESP32-CAM to broadcast its IP...");
  } else {
    Serial.println(" WiFi connection timeout!");
  }

  configTime(7 * 3600, 0, "pool.ntp.org", "time.nist.gov");
  Serial.print("Waiting for NTP sync");
  unsigned long ntpStartTime = millis();
  while (!hasValidTime() && millis() - ntpStartTime < 30000) {
    delay(500);
    Serial.print(".");
    yield();
  }
  if (hasValidTime()) {
    Serial.println(" done!");
  } else {
    Serial.println(" NTP sync timeout!");
  }

  if (!resolveAndValidateBarnId()) {
    Serial.println("Barn validation failed — retrying every 10s");
    timerValidateBarn.attach(10, tickValidateBarn);
  } else {
    startNormalOperation();
  }
}

/*********** LOOP ***********/
void loop() {
  checkUDPBroadcast();  // Listen for ESP32-CAM UDP broadcasts

  if (doValidateBarn) {
    doValidateBarn = false;
    Serial.println("Retrying barn validation...");
    if (resolveAndValidateBarnId()) {
      Serial.println("Barn validation recovered! Starting system...");
      timerValidateBarn.detach();
      barnError   = false;
      systemError = false;
      digitalWrite(LED_RED, LOW);
      startNormalOperation();
    } else {
      Serial.println("Barn validation still failing...");
    }
  }

  if (doUpdateSensors)     { doUpdateSensors = false;     updateSensors(); }
  if (doCheckWater)        { doCheckWater = false;        checkWater(); }
  if (doCheckSensorError)  { doCheckSensorError = false;  checkSensorError(); }
  if (doReadClimate)       { doReadClimate = false;       readClimate(); }
  if (doCheckFeedSchedule) { doCheckFeedSchedule = false; checkFeedSchedule(); }
  if (doFetchSchedule)     { doFetchSchedule = false;     fetchSchedule(); }
  if (doSendSensorData)    { doSendSensorData = false;    sendSensorDataBatch(); }

  if (manualPumpRunning) {
    int percent = readWaterLevel();
    if (percent >= 40) {
      digitalWrite(PUMP_PIN, LOW);
      manualPumpRunning = false;
    }
  }

  // Kiểm tra cân nặng 2 phút sau khi cho ăn
  if (checkFoodAfterFeed && millis() - lastFeedEndTime >= FOOD_CHECK_DELAY) {
    checkFoodAfterFeed = false;
    float weightCheck = getWeight();
    Serial.printf("Food check after 2min: weight = %.1fg\n", weightCheck);
    if (weightCheck <= 0) {
      foodEmptyAlert = true;
      sendAlert(WEIGHT_DEVICE_ID, "FOOD",
                "Weight reads 0 after 2 minutes of feeding - check sensor or food supply", "high");
    } else {
      foodEmptyAlert = false;
      Serial.printf("Food OK after 2min: %.1fg\n", weightCheck);
    }
  } 
}
