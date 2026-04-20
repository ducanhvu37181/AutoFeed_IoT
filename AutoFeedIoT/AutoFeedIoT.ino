// /*********** NETWORK ***********/
// #define SERVO_OPEN  60
// #define SERVO_CLOSE 10

// #include <ESP8266WiFi.h>
// #include <ESP8266HTTPClient.h>
// #include <Servo.h>
// #include "HX711.h"
// #include <time.h>
// #include "DHT.h"
// #include <ArduinoJson.h>
// #include <Ticker.h>

// /*********** API CONFIGURATION ***********/
// const char* API_BASE         = "http://192.168.1.194:5207";
// #define EP_BARN_METRICS      "/api/Barn/metrics"
// #define EP_DATA_IOT          "/api/DataIoT"
// #define EP_FEEDING_RULE_BARN "/api/FeedingRule/barn/"
// #define EP_IOT_DEVICE_BARN   "/api/IoTDevice/%d/barn"
// #define EP_BARN_FOOD         "/api/Barn/food"
// #define EP_BARN_WATER        "/api/Barn/water"

// int MY_BARN_ID = -1;

// const int TEMP_DEVICE_ID   = 1;
// const int HUMID_DEVICE_ID  = 1;
// const int WEIGHT_DEVICE_ID = 2;
// const int WATER_DEVICE_ID  = 3;

// const int ALL_DEVICE_IDS[] = { TEMP_DEVICE_ID, WEIGHT_DEVICE_ID, WATER_DEVICE_ID };
// const int DEVICE_ID_COUNT  = 3;

// /*********** PIN DEFINITIONS ***********/
// #define SERVO_PIN    D7
// #define PUMP_PIN     D1
// #define WATER_SENSOR A0
// #define HX_DT        D5
// #define HX_SCK       D6
// #define LED_GREEN    D2
// #define LED_RED      D3
// #define DHTPIN       D4
// #define DHTTYPE      DHT11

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

// /*********** TICKER FLAGS ***********/
// volatile bool doUpdateSensors     = false;
// volatile bool doCheckWater        = false;
// volatile bool doCheckSensorError  = false;
// volatile bool doReadClimate       = false;
// volatile bool doCheckFeedSchedule = false;
// volatile bool doFetchSchedule     = false;
// volatile bool doValidateBarn      = false;

// /*********** TICKER CALLBACKS ***********/
// void tickUpdateSensors()     { doUpdateSensors = true; }
// void tickCheckWater()        { doCheckWater = true; }
// void tickCheckSensorError()  { doCheckSensorError = true; }
// void tickReadClimate()       { doReadClimate = true; }
// void tickCheckFeedSchedule() { doCheckFeedSchedule = true; }
// void tickFetchSchedule()     { doFetchSchedule = true; }
// void tickValidateBarn()      { doValidateBarn = true; }

// /*********** GLOBAL VARIABLES ***********/
// bool manualPumpRunning = false;
// bool systemError       = false;
// bool testSensorError   = false;
// unsigned long lastHX711OkTime = 0;
// int hxNotReadyCount    = 0;

// char ssid[] = "DucVietAnh";
// char pass[] = "haianhem0305";

// float calibration_factor = -7050;
// int waterToday   = 0;
// float lastWeight = 0;
// bool autoMode    = true;
// int manualFoodAmount = 7;
// float FOOD_TOLERANCE = 1;
// int foodToday    = 0;

// /*********** SCHEDULE VARIABLES ***********/
// #define MAX_SLOTS 10
// int feedHours[MAX_SLOTS]     = {};
// int feedMinutes[MAX_SLOTS]   = {};
// float feedAmounts[MAX_SLOTS] = {};
// bool fedToday[MAX_SLOTS]     = {};
// int feedSlotCount             = 0;
// int lastDay                   = -1;
// int lastFeedMinute            = -1;
// bool scheduleActive           = false;

// /*********** FORWARD DECLARATIONS ***********/
// bool hasValidTime();
// void feedBySchedule();
// void fetchSchedule();
// void startNormalOperation();

// /*********** GET BARN ID FOR DEVICE ***********/
// int getBarnIdForDevice(int deviceId) {
//   if (WiFi.status() != WL_CONNECTED) {
//     Serial.println("getBarnIdForDevice: WiFi not connected");
//     return -1;
//   }

//   WiFiClient client;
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
//       systemError = true;
//       digitalWrite(LED_GREEN, LOW);
//       digitalWrite(LED_RED, HIGH);
//       return false;
//     } else {
//       Serial.printf("  Device %d: barnId=%d (OK)\n", deviceId, barnId);
//     }
//   }

//   MY_BARN_ID = resolvedBarnId;
//   Serial.printf("=== Barn ID resolved: %d ===\n", MY_BARN_ID);
//   return true;
// }

// /*********** START NORMAL OPERATION ***********/
// void startNormalOperation() {
//   fetchSchedule();
//   restoreFedToday();

//   timerUpdateSensors.attach(2,     tickUpdateSensors);
//   timerCheckWater.attach(2,         tickCheckWater);
//   timerCheckSensorError.attach(5,   tickCheckSensorError);
//   timerReadClimate.attach(15,       tickReadClimate);
//   timerCheckFeedSchedule.attach(10, tickCheckFeedSchedule);
//   timerFetchSchedule.attach(60,     tickFetchSchedule);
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

//   WiFiClient client;
//   HTTPClient http;
//   String url = String(API_BASE) + EP_FEEDING_RULE_BARN + String(MY_BARN_ID);
//   Serial.print("fetchSchedule URL: "); Serial.println(url);

//   if (!http.begin(client, url)) {
//     Serial.println("fetchSchedule: http.begin failed");
//     return;
//   }

//   http.setTimeout(10000);
//   int code = http.GET();
//   if (code != 200) {
//     Serial.print("fetchSchedule failed. Code: "); Serial.println(code);
//     http.end();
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
//     for (JsonObject slot : details) {
//       if (feedSlotCount >= MAX_SLOTS) break;
//       if (!slot["status"].as<bool>()) continue;
//       feedHours[feedSlotCount]   = slot["feedHour"].as<int>();
//       feedMinutes[feedSlotCount] = slot["feedMinute"].as<int>();
//       feedAmounts[feedSlotCount] = slot["amount"].as<float>();
//       feedSlotCount++;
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
// }

// /*********** CHECK FEED SCHEDULE ***********/
// void checkFeedSchedule() {
//   if (!scheduleActive || feedSlotCount == 0) return;
//   if (!hasValidTime()) return;

//   time_t now = time(nullptr);
//   struct tm* t = localtime(&now);
//   int currentHour        = t->tm_hour;
//   int currentMinute      = t->tm_min;
//   int currentDay         = t->tm_mday;
//   int currentTotalMinute = currentHour * 60 + currentMinute;

//   if (currentDay != lastDay) {
//     for (int i = 0; i < MAX_SLOTS; i++) fedToday[i] = false;
//     lastDay = currentDay;
//     lastFeedMinute = -1;
//     Serial.println("New day — feed flags reset");
//   }

//   if (currentTotalMinute == lastFeedMinute) return;

//   for (int i = 0; i < feedSlotCount; i++) {
//     if (!fedToday[i] &&
//         currentHour   == feedHours[i] &&
//         currentMinute == feedMinutes[i]) {
//       Serial.printf("Triggering slot %d: %02d:%02d — %.1fg\n",
//         i, feedHours[i], feedMinutes[i], feedAmounts[i]);
//       manualFoodAmount = (int)feedAmounts[i];
//       feedBySchedule();
//       fedToday[i]    = true;
//       lastFeedMinute = currentTotalMinute;
//     }
//   }
// }

// /*********** READ CLIMATE ***********/
// void readClimate() {
//   float h = dht.readHumidity();
//   float t = dht.readTemperature();

//   if (isnan(h) || isnan(t)) {
//     Serial.println("Error: Cannot read from DHT11!");
//     digitalWrite(LED_GREEN, LOW);
//     digitalWrite(LED_RED, HIGH);
//     return;
//   }

//   Serial.printf("--- CLIMATE --- Temp: %.1fC | Humidity: %.1f%%\n", t, h);

//   if (WiFi.status() == WL_CONNECTED) {
//     { // PATCH barn metrics
//       WiFiClient client; HTTPClient http;
//       String url = String(API_BASE) + EP_BARN_METRICS;
//       if (http.begin(client, url)) {
//         http.addHeader("Content-Type", "application/json");
//         String payload = "{\"barnId\":" + String(MY_BARN_ID) +
//                          ",\"temperature\":" + String(t) +
//                          ",\"humidity\":" + String(h) + "}";
//         int code = http.sendRequest("PATCH", payload);
//         Serial.print("PATCH Barn metrics: "); Serial.println(code);
//         http.end(); client.stop();
//       }
//     }
//     { // POST temperature
//       WiFiClient client; HTTPClient http;
//       String url = String(API_BASE) + EP_DATA_IOT;
//       if (http.begin(client, url)) {
//         http.addHeader("Content-Type", "application/json");
//         String payload = "{\"barnId\":" + String(MY_BARN_ID) +
//                          ",\"deviceId\":" + String(TEMP_DEVICE_ID) +
//                          ",\"value\":" + String(t) +
//                          ",\"description\":\"temperature\"}";
//         int code = http.POST(payload);
//         Serial.print("POST DataIoT temperature: "); Serial.println(code);
//         http.end(); client.stop();
//       }
//     }
//     { // POST humidity
//       WiFiClient client; HTTPClient http;
//       String url = String(API_BASE) + EP_DATA_IOT;
//       if (http.begin(client, url)) {
//         http.addHeader("Content-Type", "application/json");
//         String payload = "{\"barnId\":" + String(MY_BARN_ID) +
//                          ",\"deviceId\":" + String(HUMID_DEVICE_ID) +
//                          ",\"value\":" + String(h) +
//                          ",\"description\":\"humidity\"}";
//         int code = http.POST(payload);
//         Serial.print("POST DataIoT humidity: "); Serial.println(code);
//         http.end(); client.stop();
//       }
//     }
//   }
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

// void feedBySchedule() {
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
//     delay(10);
//     if (++safeCount > 500) break;
//   }
//   myServo.write(SERVO_CLOSE);
//   delay(1500);
  
//   float finalWeight = getWeight();
//   if (WiFi.status() == WL_CONNECTED) {
//       WiFiClient client; HTTPClient http;
//       String url = String(API_BASE) + EP_BARN_FOOD;
//       if (http.begin(client, url)) {
//         http.addHeader("Content-Type", "application/json");
//         http.setTimeout(5000);
//         String payload = "{\"barnId\":" + String(MY_BARN_ID) + 
//                      ",\"foodAmount\":" + String(finalWeight) + "}";    
//         int code = http.sendRequest("PATCH", payload);
//         Serial.printf("PATCH Barn Food (%d units): %d\n", finalWeight, code);
//         http.end();
//       }
//     }

//     if (WiFi.status() == WL_CONNECTED) {
//     WiFiClient client; HTTPClient http;
//     String url = String(API_BASE) + EP_DATA_IOT;
//       if (http.begin(client, url)) {
//         http.addHeader("Content-Type", "application/json");
//         http.setTimeout(5000);
//         String payload = "{\"barnId\":" + String(MY_BARN_ID) +
//                          ",\"deviceId\":" + String(WEIGHT_DEVICE_ID) +
//                          ",\"value\":" + String(finalWeight) +
//                          ",\"description\":\"food weight\"}";
//         int code = http.POST(payload);
//         Serial.print("POST DataIoT weight: "); Serial.println(code);
//         http.end(); client.stop();
//       }

//   float added = getWeight() - currentWeight;
//   if (added > 0) {
//     foodToday += added;

//     if (WiFi.status() == WL_CONNECTED) {
//     WiFiClient client; HTTPClient http;
//     String url = String(API_BASE) + EP_DATA_IOT;
//       if (http.begin(client, url)) {
//         http.addHeader("Content-Type", "application/json");
//         http.setTimeout(5000);
//         String payload = "{\"barnId\":" + String(MY_BARN_ID) +
//                          ",\"deviceId\":" + String(WEIGHT_DEVICE_ID) +
//                          ",\"value\":" + String(foodToday) +
//                          ",\"description\":\"food today\"}";
//         int code = http.POST(payload);
//         Serial.print("POST DataIoT weight: "); Serial.println(code);
//         http.end(); client.stop();
//       }
//     }
//     Serial.printf("Added %.1fg, total today: %dg\n", added, foodToday);
//   }
// }
// }

// /*********** WATER ***********/
// void checkWater() {
//   int water   = analogRead(WATER_SENSOR);
//   int percent = constrain(map(water, 30, 600, 0, 100), 0, 100);
//   static int sendCount = 0;

//   Serial.printf("RAW water sensor: %d | Percent: %d%%\n", water, percent);

//   if (++sendCount >= 15) {
//     sendCount = 0;
//     if (WiFi.status() == WL_CONNECTED) {
//       WiFiClient client; HTTPClient http;
//       String url = String(API_BASE) + EP_DATA_IOT;
//       if (http.begin(client, url)) {
//         http.addHeader("Content-Type", "application/json");
//         http.setTimeout(5000);
//         String payload = "{\"barnId\":" + String(MY_BARN_ID) +
//                          ",\"deviceId\":" + String(WATER_DEVICE_ID) +
//                          ",\"value\":" + String(percent) +
//                          ",\"description\":\"water\"}";
//         int code = http.POST(payload);
//         Serial.print("POST DataIoT water: "); Serial.println(code);
//         http.end(); client.stop();
//       }
//     }

//     if (WiFi.status() == WL_CONNECTED) {
//       WiFiClient client; HTTPClient http;
//       String url = String(API_BASE) + EP_BARN_WATER;
//       if (http.begin(client, url)) {
//         http.addHeader("Content-Type", "application/json");
//         http.setTimeout(5000);
//         String payload = "{\"barnId\":" + String(MY_BARN_ID) + 
//                      ",\"waterAmount\":" + String(percent) + "}";
    
//         int code = http.sendRequest("PATCH", payload);
//         Serial.printf("PATCH Barn Food (%d units): %d\n", percent, code);
//         http.end();
//       }
//     }
//   }

//   if (systemError) { digitalWrite(PUMP_PIN, LOW); return; }

//   if (autoMode) {
//     if (percent < 20 && digitalRead(PUMP_PIN) == LOW) {
//       digitalWrite(PUMP_PIN, HIGH);
//       Serial.println("AUTO: Pump ON");
//     } else if (percent >= 40 && digitalRead(PUMP_PIN) == HIGH) {
//       digitalWrite(PUMP_PIN, LOW);
//       waterToday++;
//       Serial.println("AUTO: Pump OFF");
//     }
//   }
// }

// /*********** SENSOR ERROR CHECK ***********/
// void checkSensorError() {
//   getWeight();
//   bool hxError = (hxNotReadyCount >= 6 || (millis() - lastHX711OkTime > 5000));
//   systemError  = (hxError || testSensorError);

//   if (systemError) {
//     digitalWrite(LED_GREEN, LOW); digitalWrite(LED_RED, HIGH);
//     digitalWrite(PUMP_PIN, LOW);  myServo.write(SERVO_CLOSE);
//   } else {
//     digitalWrite(LED_GREEN, HIGH); digitalWrite(LED_RED, LOW);
//   }
// }

// /*********** UPDATE SENSORS ***********/
// void updateSensors() {
//   float weight = getWeight();
//   Serial.printf("Actual weight: %.1f g\n", weight);
//   static int sendCount = 0;


//   if (++sendCount >= 15) {
//     if (WiFi.status() == WL_CONNECTED) {
//     WiFiClient client; HTTPClient http;
//     String url = String(API_BASE) + EP_DATA_IOT;
//       if (http.begin(client, url)) {
//         http.addHeader("Content-Type", "application/json");
//         http.setTimeout(5000);
//         String payload = "{\"barnId\":" + String(MY_BARN_ID) +
//                          ",\"deviceId\":" + String(WEIGHT_DEVICE_ID) +
//                          ",\"value\":" + String(weight) +
//                          ",\"description\":\"food weight\"}";
//         int code = http.POST(payload);
//         Serial.print("POST DataIoT weight: "); Serial.println(code);
//         http.end(); client.stop();
//       }

//       if (WiFi.status() == WL_CONNECTED) {
//         WiFiClient client; HTTPClient http;
//         String url = String(API_BASE) + EP_BARN_FOOD;
//         if (http.begin(client, url)) {
//           http.addHeader("Content-Type", "application/json");
//           http.setTimeout(5000);
//           String payload = "{\"barnId\":" + String(MY_BARN_ID) + 
//                        ",\"foodAmount\":" + String(weight) + "}";    
//           int code = http.sendRequest("PATCH", payload);
//           Serial.printf("PATCH Barn Food (%d units): %d\n", weight, code);
//           http.end();
//         }
//       }
//     }
//   }
// }

// /*********** HELPERS ***********/
// bool hasValidTime() {
//   return (time(nullptr) > 100000);
// }

// /*********** SETUP ***********/
// void setup() {
//   Serial.begin(115200);

//   pinMode(PUMP_PIN,  OUTPUT); digitalWrite(PUMP_PIN, LOW);
//   pinMode(LED_GREEN, OUTPUT);
//   pinMode(LED_RED,   OUTPUT);

//   myServo.attach(SERVO_PIN);
//   myServo.write(SERVO_CLOSE);

//   scale.begin(HX_DT, HX_SCK);
//   scale.set_scale(calibration_factor);
//   delay(5000);
//   scale.tare();
//   lastHX711OkTime = millis(); 

//   dht.begin();

//   WiFi.begin(ssid, pass);
//   Serial.print("Connecting to WiFi");
//   while (WiFi.status() != WL_CONNECTED) { delay(500); Serial.print("."); }
//   Serial.println(" connected!");
//   Serial.print("IP: "); Serial.println(WiFi.localIP());

//   configTime(7 * 3600, 0, "pool.ntp.org", "time.nist.gov");
//   Serial.print("Waiting for NTP sync");
//   while (!hasValidTime()) { delay(500); Serial.print("."); }
//   Serial.println(" done!");

//   if (!resolveAndValidateBarnId()) {
//     Serial.println("Barn validation failed — retrying every 10s");
//     timerValidateBarn.attach(10, tickValidateBarn); // retry, no freeze
//   } else {
//     startNormalOperation();
//   }
// }

// /*********** LOOP ***********/
// void loop() {
//   // Barn validation retry (only active when validation failed)
//   if (doValidateBarn) {
//     doValidateBarn = false;
//     Serial.println("Retrying barn validation...");
//     if (resolveAndValidateBarnId()) {
//       Serial.println("Barn validation recovered! Starting system...");
//       timerValidateBarn.detach();
//       systemError = false;
//       digitalWrite(LED_RED, LOW);
//       startNormalOperation();
//     } else {
//       Serial.println("Barn validation still failing...");
//     }
//   }

//   // Normal operation
//   if (doUpdateSensors)     { doUpdateSensors = false;     updateSensors(); }
//   if (doCheckWater)        { doCheckWater = false;        checkWater(); }
//   if (doCheckSensorError)  { doCheckSensorError = false;  checkSensorError(); }
//   if (doReadClimate)       { doReadClimate = false;       readClimate(); }
//   if (doCheckFeedSchedule) { doCheckFeedSchedule = false; checkFeedSchedule(); }
//   if (doFetchSchedule)     { doFetchSchedule = false;     fetchSchedule(); }

//   if (manualPumpRunning) {
//     int water   = analogRead(WATER_SENSOR);
//     int percent = constrain(map(water, 30, 600, 0, 100), 0, 100);
//     if (percent >= 40) {
//       digitalWrite(PUMP_PIN, LOW);
//       manualPumpRunning = false;
//     }
//   }
// }

/*********** NETWORK ***********/
#define SERVO_OPEN  30
#define SERVO_CLOSE 130

#include <ESP8266WiFi.h>
#include <ESP8266HTTPClient.h>
#include <Servo.h>
#include "HX711.h"
#include <time.h>
#include "DHT.h"
#include <ArduinoJson.h>
#include <Ticker.h>

/*********** API CONFIGURATION ***********/
const char* API_BASE         = "http://192.168.145.30:5207";
#define EP_BARN_METRICS      "/api/Barn/metrics"
#define EP_DATA_IOT          "/api/DataIoT"
#define EP_FEEDING_RULE_BARN "/api/FeedingRule/barn/"
#define EP_IOT_DEVICE_BARN   "/api/IoTDevice/%d/barn"
#define EP_BARN_FOOD         "/api/Barn/food"
#define EP_BARN_WATER        "/api/Barn/water"
#define EP_ERROR_IOT         "/api/ErrorIoT"
#define EP_BARN_IMAGE        "/api/BarnImage/"

/*********** ESP32-CAM CONFIGURATION ***********/
const char* ESP32_CAM_IP = "192.168.145.133";  // Update with actual ESP32-CAM IP

int MY_BARN_ID = -1;

const int TEMP_DEVICE_ID   = 1;
const int HUMID_DEVICE_ID  = 1;
const int WEIGHT_DEVICE_ID = 2;
const int WATER_DEVICE_ID  = 3;

const int ALL_DEVICE_IDS[] = { TEMP_DEVICE_ID, WEIGHT_DEVICE_ID, WATER_DEVICE_ID };
const int DEVICE_ID_COUNT  = 3;

/*********** PIN DEFINITIONS ***********/
#define SERVO_PIN    D7
#define PUMP_PIN     D1
#define WATER_SENSOR A0
#define HX_DT        D5
#define HX_SCK       D6
#define LED_GREEN    D2
#define LED_RED      D3
#define DHTPIN       D4
#define DHTTYPE      DHT11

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

/*********** TICKER FLAGS ***********/
volatile bool doUpdateSensors     = false;
volatile bool doCheckWater        = false;
volatile bool doCheckSensorError  = false;
volatile bool doReadClimate       = false;
volatile bool doCheckFeedSchedule = false;
volatile bool doFetchSchedule     = false;
volatile bool doValidateBarn      = false;

/*********** TICKER CALLBACKS ***********/
void tickUpdateSensors()     { doUpdateSensors = true; }
void tickCheckWater()        { doCheckWater = true; }
void tickCheckSensorError()  { doCheckSensorError = true; }
void tickReadClimate()       { doReadClimate = true; }
void tickCheckFeedSchedule() { doCheckFeedSchedule = true; }
void tickFetchSchedule()     { doFetchSchedule = true; }
void tickValidateBarn()      { doValidateBarn = true; }

/*********** GLOBAL VARIABLES ***********/
bool manualPumpRunning = false;
bool systemError       = false;
bool testSensorError   = false;
bool barnError         = false;
unsigned long lastHX711OkTime = 0;
int hxNotReadyCount    = 0;

char ssid[] = "Gucks";
char pass[] = "Dava3577@";

float calibration_factor = -7050;
int waterToday   = 0;
float lastWeight = 0;
bool autoMode    = true;
int manualFoodAmount = 7;
float FOOD_TOLERANCE = 1;
float foodToday  = 0;

/*********** ALERT VARIABLES ***********/
int dhtFailCount              = 0;
bool dhtError                 = false;
bool pumpError                = false;
unsigned long pumpOnStartTime = 0;
#define PUMP_ALERT_TIMEOUT    30000   // 30s pump ON without water rising
#define DHT_FAIL_THRESHOLD    3       // 3 consecutive failures (~45s)
bool checkFoodAfterFeed       = false;
unsigned long lastFeedEndTime = 0;
#define FOOD_CHECK_DELAY      120000  // 2 minutes
bool foodEmptyAlert           = false;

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

/*********** GET BARN ID FOR DEVICE ***********/
int getBarnIdForDevice(int deviceId) {
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("getBarnIdForDevice: WiFi not connected");
    return -1;
  }

  WiFiClient client;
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
  fetchSchedule();
  restoreFedToday();

  timerUpdateSensors.attach(1,      tickUpdateSensors);
  timerCheckWater.attach(2,         tickCheckWater);
  timerCheckSensorError.attach(5,   tickCheckSensorError);
  timerReadClimate.attach(15,       tickReadClimate);
  timerCheckFeedSchedule.attach(10, tickCheckFeedSchedule);
  timerFetchSchedule.attach(60,     tickFetchSchedule);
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

  WiFiClient client;
  HTTPClient http;
  String url = String(API_BASE) + EP_FEEDING_RULE_BARN + String(MY_BARN_ID);
  Serial.print("fetchSchedule URL: "); Serial.println(url);

  if (!http.begin(client, url)) {
    Serial.println("fetchSchedule: http.begin failed");
    return;
  }

  http.setTimeout(10000);
  int code = http.GET();
  if (code != 200) {
    Serial.print("fetchSchedule failed. Code: "); Serial.println(code);
    http.end();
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
    for (JsonObject slot : details) {
      if (feedSlotCount >= MAX_SLOTS) break;
      if (!slot["status"].as<bool>()) continue;
      feedHours[feedSlotCount]   = slot["feedHour"].as<int>();
      feedMinutes[feedSlotCount] = slot["feedMinute"].as<int>();
      feedAmounts[feedSlotCount] = slot["amount"].as<float>();
      feedRuleIds[feedSlotCount] = rule["ruleId"].as<int>();
      feedSlotIds[feedSlotCount] = slot["ruleDetailId"].as<int>();
      feedSlotCount++;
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
}

/*********** CHECK FEED SCHEDULE ***********/
void checkFeedSchedule() {
  if (!scheduleActive || feedSlotCount == 0) return;
  if (!hasValidTime()) return;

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
    foodToday      = 0;  // reset daily food counter
    Serial.println("New day — feed flags reset");
  }

  if (currentTotalMinute == lastFeedMinute) return;

  for (int i = 0; i < feedSlotCount; i++) {
    if (!fedToday[i] &&
        currentHour   == feedHours[i] &&
        currentMinute == feedMinutes[i]) {
      Serial.printf("Triggering slot %d: %02d:%02d — %.1fg\n",
        i, feedHours[i], feedMinutes[i], feedAmounts[i]);
      manualFoodAmount = (int)feedAmounts[i];
      feedBySchedule(feedRuleIds[i], feedSlotIds[i]);
      fedToday[i]    = true;
      lastFeedMinute = currentTotalMinute;
    }
  }
}

/*********** SEND ALERT ***********/
void sendAlert(int deviceId, const char* alertType, const char* message, const char* severity) {
  Serial.printf("!!! ALERT [%s][%s]: %s !!!\n", alertType, severity, message);
  digitalWrite(LED_RED, HIGH);

  if (WiFi.status() == WL_CONNECTED && MY_BARN_ID != -1) {
    WiFiClient client; HTTPClient http;
    String url = String(API_BASE) + EP_ERROR_IOT;
    if (http.begin(client, url)) {
      http.addHeader("Content-Type", "application/json");
      http.setTimeout(5000);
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

  Serial.printf("--- CLIMATE --- Temp: %.1fC | Humidity: %.1f%%\n", t, h);

  if (WiFi.status() == WL_CONNECTED) {
    { // PATCH barn metrics
      WiFiClient client; HTTPClient http;
      String url = String(API_BASE) + EP_BARN_METRICS;
      if (http.begin(client, url)) {
        http.addHeader("Content-Type", "application/json");
        String payload = "{\"barnId\":" + String(MY_BARN_ID) +
                         ",\"temperature\":" + String(t) +
                         ",\"humidity\":" + String(h) + "}";
        int code = http.sendRequest("PATCH", payload);
        Serial.print("PATCH Barn metrics: "); Serial.println(code);
        http.end(); client.stop();
      }
    }
    { // POST temperature
      WiFiClient client; HTTPClient http;
      String url = String(API_BASE) + EP_DATA_IOT;
      if (http.begin(client, url)) {
        http.addHeader("Content-Type", "application/json");
        String payload = "{\"barnId\":" + String(MY_BARN_ID) +
                         ",\"deviceId\":" + String(TEMP_DEVICE_ID) +
                         ",\"value\":" + String(t) +
                         ",\"description\":\"temperature\"}";
        int code = http.POST(payload);
        Serial.print("POST DataIoT temperature: "); Serial.println(code);
        http.end(); client.stop();
      }
    }
    { // POST humidity
      WiFiClient client; HTTPClient http;
      String url = String(API_BASE) + EP_DATA_IOT;
      if (http.begin(client, url)) {
        http.addHeader("Content-Type", "application/json");
        String payload = "{\"barnId\":" + String(MY_BARN_ID) +
                         ",\"deviceId\":" + String(HUMID_DEVICE_ID) +
                         ",\"value\":" + String(h) +
                         ",\"description\":\"humidity\"}";
        int code = http.POST(payload);
        Serial.print("POST DataIoT humidity: "); Serial.println(code);
        http.end(); client.stop();
      }
    }
  }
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
    delay(10);
    if (++safeCount > 500) break;
  }
  myServo.write(SERVO_CLOSE);
  delay(1500);
  capturePhoto(ruleId, slotId);

  float finalWeight = getWeight();
  float added = finalWeight - currentWeight;
  if (added > 0) {
    foodToday += added;
    Serial.printf("Added %.1fg, total today: %.1fg\n", added, foodToday);
  }

  if (WiFi.status() == WL_CONNECTED) {
    { // PATCH barn food amount (current bowl weight)
      WiFiClient client; HTTPClient http;
      String url = String(API_BASE) + EP_BARN_FOOD;
      if (http.begin(client, url)) {
        http.addHeader("Content-Type", "application/json");
        http.setTimeout(5000);
        String payload = "{\"barnId\":" + String(MY_BARN_ID) +
                         ",\"foodAmount\":" + String(finalWeight) + "}";
        int code = http.sendRequest("PATCH", payload);
        Serial.print("PATCH Barn food: "); Serial.println(code);
        http.end(); client.stop();
      }
    }
    { // POST DataIoT weight — bowl weight after feeding
      WiFiClient client; HTTPClient http;
      String url = String(API_BASE) + EP_DATA_IOT;
      if (http.begin(client, url)) {
        http.addHeader("Content-Type", "application/json");
        http.setTimeout(5000);
        String payload = "{\"barnId\":" + String(MY_BARN_ID) +
                         ",\"deviceId\":" + String(WEIGHT_DEVICE_ID) +
                         ",\"value\":" + String(finalWeight) +
                         ",\"description\":\"food weight after feeding\"}";
        int code = http.POST(payload);
        Serial.print("POST DataIoT food weight: "); Serial.println(code);
        http.end(); client.stop();
      }
    }
    { // POST DataIoT — total food dispensed today
      WiFiClient client; HTTPClient http;
      String url = String(API_BASE) + EP_DATA_IOT;
      if (http.begin(client, url)) {
        http.addHeader("Content-Type", "application/json");
        http.setTimeout(5000);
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

  // Start 2-minute timer to check if food weight is still 0
  checkFoodAfterFeed = true;
  lastFeedEndTime = millis();
  foodEmptyAlert = false;
  Serial.println("Food check scheduled in 2 minutes");
}

/*********** WATER ***********/
void checkWater() {
  int water   = analogRead(WATER_SENSOR);
  int percent = constrain(map(water, 30, 600, 0, 100), 0, 100);
  static int sendCount = 0;

  Serial.printf("RAW water sensor: %d | Percent: %d%%\n", water, percent);

  if (++sendCount >= 15) {
    sendCount = 0;
    if (WiFi.status() == WL_CONNECTED) {
      { // POST DataIoT water level
        WiFiClient client; HTTPClient http;
        String url = String(API_BASE) + EP_DATA_IOT;
        if (http.begin(client, url)) {
          http.addHeader("Content-Type", "application/json");
          http.setTimeout(5000);
          String payload = "{\"barnId\":" + String(MY_BARN_ID) +
                           ",\"deviceId\":" + String(WATER_DEVICE_ID) +
                           ",\"value\":" + String(percent) +
                           ",\"description\":\"water level\"}";
          int code = http.POST(payload);
          Serial.print("POST DataIoT water: "); Serial.println(code);
          http.end(); client.stop();
        }
      }
      { // PATCH barn water amount
        WiFiClient client; HTTPClient http;
        String url = String(API_BASE) + EP_BARN_WATER;
        if (http.begin(client, url)) {
          http.addHeader("Content-Type", "application/json");
          http.setTimeout(5000);
          String payload = "{\"barnId\":" + String(MY_BARN_ID) +
                           ",\"waterAmount\":" + String(percent) + "}";
          int code = http.sendRequest("PATCH", payload);
          Serial.print("PATCH Barn water: "); Serial.println(code);
          http.end(); client.stop();
        }
      }
    }
  }

  if (autoMode && !systemError) {
    if (percent < 20 && digitalRead(PUMP_PIN) == LOW) {
      digitalWrite(PUMP_PIN, HIGH);
      pumpOnStartTime = millis();
      pumpError = false;
      Serial.println("AUTO: Pump ON");
    } else if (percent >= 40 && digitalRead(PUMP_PIN) == HIGH) {
      digitalWrite(PUMP_PIN, LOW);
      pumpOnStartTime = 0;
      pumpError = false;
      waterToday++;
      Serial.println("AUTO: Pump OFF");
    }
  }

  // Pump malfunction: pump ON > 30s but water still <= 15%
  if (digitalRead(PUMP_PIN) == HIGH && pumpOnStartTime > 0 &&
      millis() - pumpOnStartTime > PUMP_ALERT_TIMEOUT &&
      percent <= 15 && !pumpError) {
    pumpError = true;
    sendAlert(WATER_DEVICE_ID, "PUMP", "Pump is running but water level not rising (<=15%)", "high");
  }

  // System error: force pump OFF
  if (systemError) {
    digitalWrite(PUMP_PIN, LOW);
  }
}

/*********** SENSOR ERROR CHECK ***********/
void checkSensorError() {
  getWeight();
  bool hxError = (hxNotReadyCount >= 6 || (millis() - lastHX711OkTime > 5000));
  systemError  = (hxError || testSensorError || barnError || dhtError || pumpError || foodEmptyAlert);

  if (systemError) {
    digitalWrite(LED_GREEN, LOW); digitalWrite(LED_RED, HIGH);
    digitalWrite(PUMP_PIN, LOW);  myServo.write(SERVO_CLOSE);
  } else {
    digitalWrite(LED_GREEN, HIGH); digitalWrite(LED_RED, LOW);
  }
}

/*********** UPDATE SENSORS ***********/
void updateSensors() {
  float weight = getWeight();
  Serial.printf("Actual weight: %.1f g\n", weight);
  static int sendCount = 0;

  if (++sendCount >= 15) {
    sendCount = 0;
    if (WiFi.status() == WL_CONNECTED) {
      { // POST DataIoT current weight
        WiFiClient client; HTTPClient http;
        String url = String(API_BASE) + EP_DATA_IOT;
        if (http.begin(client, url)) {
          http.addHeader("Content-Type", "application/json");
          http.setTimeout(5000);
          String payload = "{\"barnId\":" + String(MY_BARN_ID) +
                           ",\"deviceId\":" + String(WEIGHT_DEVICE_ID) +
                           ",\"value\":" + String(weight) +
                           ",\"description\":\"food weight\"}";
          int code = http.POST(payload);
          Serial.print("POST DataIoT weight: "); Serial.println(code);
          http.end(); client.stop();
        }
      }
      { // PATCH barn food amount (current bowl weight)
        WiFiClient client; HTTPClient http;
        String url = String(API_BASE) + EP_BARN_FOOD;
        if (http.begin(client, url)) {
          http.addHeader("Content-Type", "application/json");
          http.setTimeout(5000);
          String payload = "{\"barnId\":" + String(MY_BARN_ID) +
                           ",\"foodAmount\":" + String(weight) + "}";
          int code = http.sendRequest("PATCH", payload);
          Serial.print("PATCH Barn food: "); Serial.println(code);
          http.end(); client.stop();
        }
      }
    }
  }
}

/*********** ESP32-CAM CAPTURE ***********/
void capturePhoto(int ruleId, int slotId) {
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("capturePhoto: WiFi not connected");
    return;
  }

  WiFiClient client;
  HTTPClient http;
  String desc = "Barn" + String(MY_BARN_ID) + "_Rule" + String(ruleId) + "_Slot" + String(slotId);
  String url = String("http://") + ESP32_CAM_IP +
               "/capture?barnId=" + String(MY_BARN_ID) +
               "&description=" + desc;
  Serial.print("Requesting capture: "); Serial.println(url);

  if (!http.begin(client, url)) {
    Serial.println("capturePhoto: http.begin failed");
    return;
  }

  http.setTimeout(15000);
  int code = http.GET();
  Serial.printf("ESP32-CAM capture+upload: HTTP %d\n", code);
  http.end();
  client.stop();
}

/*********** HELPERS ***********/
bool hasValidTime() {
  return (time(nullptr) > 100000);
}

/*********** SETUP ***********/
void setup() {
  Serial.begin(115200);

  pinMode(PUMP_PIN,  OUTPUT); digitalWrite(PUMP_PIN, LOW);
  pinMode(LED_GREEN, OUTPUT);
  pinMode(LED_RED,   OUTPUT);

  myServo.attach(SERVO_PIN);
  myServo.write(SERVO_CLOSE);

  scale.begin(HX_DT, HX_SCK);
  scale.set_scale(calibration_factor);
  delay(5000);
  scale.tare();
  lastHX711OkTime = millis();

  dht.begin();

  WiFi.begin(ssid, pass);
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) { delay(500); Serial.print("."); }
  Serial.println(" connected!");
  Serial.print("IP: "); Serial.println(WiFi.localIP());

  configTime(7 * 3600, 0, "pool.ntp.org", "time.nist.gov");
  Serial.print("Waiting for NTP sync");
  while (!hasValidTime()) { delay(500); Serial.print("."); }
  Serial.println(" done!");

  if (!resolveAndValidateBarnId()) {
    Serial.println("Barn validation failed — retrying every 10s");
    timerValidateBarn.attach(10, tickValidateBarn);
  } else {
    startNormalOperation();
  }
}

/*********** LOOP ***********/
void loop() {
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

  if (manualPumpRunning) {
    int water   = analogRead(WATER_SENSOR);
    int percent = constrain(map(water, 30, 600, 0, 100), 0, 100);
    if (percent >= 40) {
      digitalWrite(PUMP_PIN, LOW);
      manualPumpRunning = false;
    }
  }

  // Check food weight 2 minutes after feeding
  if (checkFoodAfterFeed && millis() - lastFeedEndTime >= FOOD_CHECK_DELAY) {
    checkFoodAfterFeed = false;
    float weightCheck = getWeight();
    Serial.printf("Food check after 2min: weight = %.1fg\n", weightCheck);
    if (weightCheck <= 0) {
      foodEmptyAlert = true;
      sendAlert(WEIGHT_DEVICE_ID, "FOOD", "Weight reads 0 after 2 minutes of feeding - check sensor or food supply", "high");
    } else {
      foodEmptyAlert = false;
      Serial.printf("Food OK after 2min: %.1fg\n", weightCheck);
    }
  }
}