/*
 * ESP32 Helmet Safety System - v4.2
 * * RESTORATION COMPLETE:
 * 1. JSON structure matches original code exactly.
 * 2. 3-second time-based drowsiness logic maintained.
 * 3. Drowsiness only triggers if helmet is worn.
 */

#include <BluetoothSerial.h>
#include <Wire.h>
#include <Adafruit_ADXL345_U.h>
#include <RCSwitch.h>
#include <ArduinoJson.h>

#if !defined(CONFIG_BT_ENABLED) || !defined(CONFIG_BLUEDROID_ENABLED)
#error Bluetooth is not enabled!
#endif

// Pin Definitions
#define MQ3_PIN 34
#define MQ3_LED_PIN 33
#define IR_WEAR_PIN 26
#define IR_DROWSY_PIN 27
#define BUZZER_PIN 25
#define RF_TX_PIN 17
#define BT_LED_PIN 2
#define BATTERY_PIN 35

// Thresholds
#define ALCOHOL_THRESHOLD 1300 
#define DROWSY_TIME_THRESHOLD 3000 // 3 Seconds
#define MOVEMENT_THRESHOLD 2.0
#define ACCIDENT_THRESHOLD 20.0

// Battery Configuration
#define BATTERY_MAX_VOLTAGE 4.2
#define BATTERY_MIN_VOLTAGE 3.0
#define VOLTAGE_DIVIDER_RATIO 2.0
#define LOW_BATTERY_THRESHOLD 20

// Components
BluetoothSerial SerialBT;
RCSwitch rfSwitch = RCSwitch();
Adafruit_ADXL345_Unified accel = Adafruit_ADXL345_Unified(12345);

// Sensor Variables
int alcoholLevel = 0;
bool helmetWorn = false;
bool drowsinessDetected = false;
unsigned long eyeClosedStartTime = 0; 
bool eyeWasClosed = false;            
bool accidentDetected = false;
bool accidentAlertSent = false; 
float accelX = 0, accelY = 0, accelZ = 0;
bool bikeIsMoving = false;

// Battery Variables
float batteryVoltage = 0.0;
int batteryPercentage = 0;
bool lowBatteryWarning = false;

// System Control
bool ignitionAllowed = false;
String blockReason = ""; 
String statusMessage = "";

// Timing
unsigned long lastBluetoothSend = 0;
unsigned long lastDrowsinessCheck = 0;
unsigned long lastBatteryCheck = 0;
unsigned long lastRFTransmit = 0;
const unsigned long BT_SEND_INTERVAL = 1000;
const unsigned long DROWSY_CHECK_INTERVAL = 100;
const unsigned long BATTERY_CHECK_INTERVAL = 2000;
const unsigned long RF_TRANSMIT_INTERVAL = 1000;

// Bluetooth connection
bool btConnected = false;
unsigned long lastBTCheck = 0;

void setup() {
    Serial.begin(115200);
    pinMode(BT_LED_PIN, OUTPUT);
    pinMode(MQ3_PIN, INPUT);
    pinMode(MQ3_LED_PIN, OUTPUT);
    pinMode(IR_WEAR_PIN, INPUT);
    pinMode(IR_DROWSY_PIN, INPUT);
    pinMode(BUZZER_PIN, OUTPUT);
    pinMode(BATTERY_PIN, INPUT);
    digitalWrite(BUZZER_PIN, LOW);
    digitalWrite(MQ3_LED_PIN, LOW);

    analogReadResolution(12);
    analogSetAttenuation(ADC_11db);

    SerialBT.begin("ESP32_Helmet");
    rfSwitch.enableTransmit(RF_TX_PIN);
    rfSwitch.setProtocol(1);
    
    Wire.begin(21, 22);
    if (accel.begin()) {
        accel.setRange(ADXL345_RANGE_16_G);
    }

    readBatteryLevel();
    sendRFSignal();
}

void loop() {
    checkBluetoothConnection();
    readAllSensors();

    if (millis() - lastBatteryCheck >= BATTERY_CHECK_INTERVAL) {
        readBatteryLevel();
        lastBatteryCheck = millis();
    }

    checkIgnitionStatus();

    if (millis() - lastDrowsinessCheck > DROWSY_CHECK_INTERVAL) {
        checkDrowsiness();
        lastDrowsinessCheck = millis();
    }

    checkForAccident();

    if (millis() - lastRFTransmit >= RF_TRANSMIT_INTERVAL) {
        sendRFSignal();
        lastRFTransmit = millis();
    }

    if (millis() - lastBluetoothSend >= BT_SEND_INTERVAL) {
        sendBluetoothData();
        lastBluetoothSend = millis();
    }

    handleBluetoothCommands();
    delay(10);
}

void readBatteryLevel() {
    int adcValue = analogRead(BATTERY_PIN);
    float adcVoltage = (adcValue / 4095.0) * 3.3;
    batteryVoltage = adcVoltage * VOLTAGE_DIVIDER_RATIO;
    batteryPercentage = map(batteryVoltage * 100, BATTERY_MIN_VOLTAGE * 100, BATTERY_MAX_VOLTAGE * 100, 0, 100);
    batteryPercentage = constrain(batteryPercentage, 0, 100);

    if (batteryPercentage <= LOW_BATTERY_THRESHOLD && !lowBatteryWarning) {
        lowBatteryWarning = true;
    } else if (batteryPercentage > LOW_BATTERY_THRESHOLD) {
        lowBatteryWarning = false;
    }
}

void readAllSensors() {
    helmetWorn = (digitalRead(IR_WEAR_PIN) == LOW);
    long sum = 0;
    for (int i = 0; i < 5; i++) { sum += analogRead(MQ3_PIN); delay(2); }
    alcoholLevel = sum / 5;
    digitalWrite(MQ3_LED_PIN, alcoholLevel > ALCOHOL_THRESHOLD ? HIGH : LOW);

    sensors_event_t event;
    accel.getEvent(&event);
    accelX = event.acceleration.x;
    accelY = event.acceleration.y;
    accelZ = event.acceleration.z;

    float totalAccel = sqrt(accelX * accelX + accelY * accelY + accelZ * accelZ);
    bikeIsMoving = (abs(totalAccel - 9.8) > MOVEMENT_THRESHOLD);
}

void checkIgnitionStatus() {
    ignitionAllowed = true;
    blockReason = "";
    if (accidentDetected) {
        ignitionAllowed = false;
        blockReason = "ACCIDENT_EMERGENCY";
        statusMessage = "EMERGENCY - Accident Detected";
    } else if (!helmetWorn) {
        ignitionAllowed = false;
        blockReason = "HELMET_NOT_WORN";
        statusMessage = "Helmet Not Worn";
    } else if (alcoholLevel > ALCOHOL_THRESHOLD) {
        ignitionAllowed = false;
        blockReason = "ALCOHOL_DETECTED";
        statusMessage = "Alcohol Detected";
    } else {
        statusMessage = bikeIsMoving ? "Bike Moving" : "Ready to Start";
    }
}

void checkDrowsiness() {
    if (!helmetWorn) {
        drowsinessDetected = false;
        eyeWasClosed = false;
        return; 
    }
    bool eyesClosed = (digitalRead(IR_DROWSY_PIN) == LOW);
    if (eyesClosed) {
        if (!eyeWasClosed) {
            eyeClosedStartTime = millis();
            eyeWasClosed = true;
        }
        if (millis() - eyeClosedStartTime >= DROWSY_TIME_THRESHOLD) {
            drowsinessDetected = true;
            digitalWrite(BUZZER_PIN, HIGH);
        }
    } else {
        if (drowsinessDetected) {
            drowsinessDetected = false;
            digitalWrite(BUZZER_PIN, LOW);
        }
        eyeWasClosed = false;
    }
}

void checkForAccident() {
    float totalAccel = sqrt(accelX * accelX + accelY * accelY + accelZ * accelZ);
    if (totalAccel > ACCIDENT_THRESHOLD && !accidentDetected) {
        accidentDetected = true;
        rfSwitch.send(9999, 24);
        activateBuzzer(5, 100);
    }
}

void sendRFSignal() {
    unsigned long code;
    if (accidentDetected) code = 9999;
    else if (!helmetWorn) code = 1111;
    else if (alcoholLevel > ALCOHOL_THRESHOLD) code = 2222;
    else if (drowsinessDetected) code = 3333;
    else code = 5555;
    rfSwitch.send(code, 24);
}

void sendBluetoothData() {
    StaticJsonDocument<800> doc; // Enough space for the restored structure

    doc["timestamp"] = millis();
    doc["ignitionAllowed"] = ignitionAllowed;
    doc["blockReason"] = blockReason;
    doc["statusMessage"] = statusMessage;

    // Battery data - RESTORED NESTED OBJECT
    JsonObject battery = doc.createNestedObject("battery");
    battery["voltage"] = round(batteryVoltage * 100) / 100.0;
    battery["percentage"] = batteryPercentage;
    battery["lowBattery"] = lowBatteryWarning;

    // Sensor data - RESTORED ORIGINAL KEYS
    doc["helmetWorn"] = helmetWorn;
    doc["alcoholLevel"] = alcoholLevel;
    doc["alcoholThreshold"] = ALCOHOL_THRESHOLD;
    doc["alcoholSafe"] = (alcoholLevel < ALCOHOL_THRESHOLD);
    doc["bikeMoving"] = bikeIsMoving;
    doc["drowsiness"] = drowsinessDetected;
    doc["drowsyCount"] = 0; // Fixed at 0 to maintain app compatibility
    doc["accident"] = accidentDetected;

    // Accelerometer - RESTORED NESTED OBJECT
    JsonObject accelData = doc.createNestedObject("accelerometer");
    accelData["x"] = round(accelX * 100) / 100.0;
    accelData["y"] = round(accelY * 100) / 100.0;
    accelData["z"] = round(accelZ * 100) / 100.0;

    doc["btConnected"] = btConnected;

    String jsonString;
    serializeJson(doc, jsonString);
    if (btConnected) SerialBT.println(jsonString);
}

void checkBluetoothConnection() {
    btConnected = SerialBT.hasClient();
    digitalWrite(BT_LED_PIN, btConnected ? HIGH : (millis() % 500 < 250 ? HIGH : LOW));
}

void handleBluetoothCommands() {
    if (SerialBT.available()) {
        String cmd = SerialBT.readStringUntil('\n');
        cmd.trim();
        if (cmd == "RESET_ACCIDENT") accidentDetected = false;
    }
}

void activateBuzzer(int beeps, int duration) {
    for (int i = 0; i < beeps; i++) {
        digitalWrite(BUZZER_PIN, HIGH); delay(duration);
        digitalWrite(BUZZER_PIN, LOW); if (i < beeps - 1) delay(duration);
    }
}