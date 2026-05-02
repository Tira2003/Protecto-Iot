# Protecto - Smart Helmet Safety System

[![License:
MIT](https://img.shields.io/badge/License-MIT-blue.svg)](https://opensource.org/licenses/MIT)
[![IoT](https://img.shields.io/badge/IoT-Enabled-green.svg)](https://github.com)
[![Platform](https://img.shields.io/badge/Platform-Android-brightgreen.svg)](https://www.android.com/)

> **Proud to present Protecto** - A comprehensive Smart Helmet Safety
> System that combines IoT hardware with an Android mobile application
> to monitor rider conditions and prevent accidents through real-time
> emergency response.

------------------------------------------------------------------------

## Table of Contents

-   [Overview](#overview)
-   [Features](#features)
-   [System Architecture](#system-architecture)
-   [Hardware Components](#hardware-components)
-   [Software Components](#software-components)
-   [Installation](#installation)
-   [Wiring Diagrams](#wiring-diagrams)
-   [Usage](#usage)
-   [How It Works](#how-it-works)
-   [API & Communication](#api--communication)
-   [Safety Features](#safety-features)
-   [Troubleshooting](#troubleshooting)
-   [Contributing](#contributing)
-   [License](#license)
-   [Team](#team)

------------------------------------------------------------------------

## Overview

**Protecto** is an innovative IoT-based smart helmet system designed to
enhance motorcycle rider safety. The system integrates multiple sensors,
wireless communication, and a mobile application to provide
comprehensive safety monitoring and emergency response capabilities.

### **The Problem**

-   Motorcycle accidents cause thousands of deaths annually
-   Drunk driving remains a major safety concern
-   Drowsy driving leads to preventable accidents
-   Delayed emergency response costs lives
-   Difficulty locating accident victims quickly

### **Our Solution**

Protecto addresses these challenges through: - Real-time rider condition
monitoring - Preventive safety measures (alcohol & drowsiness
detection) - Automatic accident detection and emergency alerts -
GPS-based location sharing for rapid response - Ignition control to
prevent unsafe riding conditions

------------------------------------------------------------------------

## Features

### **Helmet Monitoring System**

-   **Real-time Bluetooth Connectivity** - Continuous data transmission
    to mobile app
-   **Battery Monitoring** - Track helmet unit power levels
-   **Status Indicators** - LED alerts for various safety conditions

### **Safety Detection Systems**

#### Helmet Wear Detection

-   IR sensor detects if helmet is properly worn
-   Prevents motorcycle ignition if helmet not worn
-   Ensures rider compliance with safety gear

#### Alcohol Detection (MQ3 Sensor)

-   Pre-ride alcohol breath analysis
-   Visual LED indicator when alcohol detected
-   Automatic ignition blocking if alcohol level exceeds threshold
-   Normal range: 380-400, Alert threshold: \>500

#### Drowsiness Detection

-   Eye blink monitoring using IR sensor
-   Real-time drowsiness analysis while riding
-   Instant buzzer alerts when drowsiness detected
-   Continuous monitoring during ride

#### Accident & Fall Detection

-   ADXL345 accelerometer for impact detection
-   Detects sudden acceleration/deceleration
-   Threshold: \>20 m/s indicates accident
-   Immediate emergency alert activation

### **Emergency Response System**

#### Automatic SOS with GPS

-   Instant GPS location capture on accident
-   Live location sharing with emergency contacts
-   Accurate positioning for rapid rescue

#### Emergency Communication

-   **Automatic SMS** - Pre-configured emergency contacts
-   **Auto-call System** - Immediate voice call to emergency number
-   **Emergency Alert** - Notification to all saved contacts

#### Alert Systems

-   **Audio Alerts** - Voice warnings for various conditions
-   **Vibration Warnings** - Haptic feedback for critical alerts
-   **Visual Indicators** - LED status lights on helmet

### **Motorcycle Control**

-   **Wireless RF Communication** - 433MHz for ignition control
-   **Smart Relay System** - Remote ignition enable/disable
-   **Safety Timeout Protection** - Prevents unauthorized operation
-   **Range** - Up to 100 meters with antenna

------------------------------------------------------------------------

## System Architecture


                          PROTECTO SYSTEM                         


             
       HELMET UNIT                    MOTORCYCLE UNIT    
       (ESP32 Based)       RF    (Arduino Uno)      
                           433MHz                        
       MQ3 Alcohol                   RF Receiver       
       IR Helmet Wear                Relay Module      
       IR Drowsiness                 Buzzer/LED        
       ADXL345 Accel                 Status Indicator  
       Buzzer                                           
       Battery Monitor              Controls:           
       RF Transmitter                Ignition System  
                                                         
           Bluetooth               
                         
          
       ANDROID APP      
                        
        Dashboard      
        GPS Track      
        SOS Alert      
        Emergency      
         Contacts       
          

------------------------------------------------------------------------

## Hardware Components

### **Helmet Unit (ESP32)**

  Component           Model             Purpose                    Pin Connection
  ------------------- ----------------- -------------------------- -----------------
  Microcontroller     ESP32 DevKit      Main processor             \-
  Alcohol Sensor      MQ3               Breath alcohol detection   GPIO34 (ADC)
  Helmet Sensor       IR Proximity      Helmet wear detection      GPIO26
  Drowsiness Sensor   IR Reflective     Eye blink detection        GPIO27
  Accelerometer       ADXL345           Fall/accident detection    I2C (GPIO21/22)
  Buzzer              Active Buzzer     Audio alerts               GPIO25
  LED Indicator       Red LED           Alcohol status             GPIO33
  RF Transmitter      433MHz            Wireless control           GPIO17
  Battery Monitor     Voltage Divider   Power level tracking       GPIO35
  Battery             3.7V LiPo         Power supply               VIN/GND

### **Motorcycle Unit (Arduino Uno)**

  Component         Model           Purpose               Pin Connection
  ----------------- --------------- --------------------- ----------------
  Microcontroller   Arduino Uno     Receiver controller   \-
  RF Receiver       433MHz          Receive commands      Pin 2 (INT0)
  Relay Module      5V Relay        Ignition control      Pin 8
  Buzzer            Active Buzzer   Alerts                Pin 7
  Status LED        Built-in        System status         Pin 13
  Power Supply      12V to 5V       Voltage regulation    VIN/GND

### **Mobile Application**

  Feature         Technology              Purpose
  --------------- ----------------------- -------------------
  Platform        Android (Kotlin)        Mobile interface
  Connectivity    Bluetooth Classic       Data reception
  Location        GPS/Location Services   Position tracking
  Communication   SMS/Phone APIs          Emergency alerts
  Notifications   Android Notifications   User alerts

------------------------------------------------------------------------

## Software Components

### **1. Helmet Unit Firmware (ESP32)**

-   **Language:** C++ (Arduino Framework)
-   **Libraries:**
    -   `BluetoothSerial` - Bluetooth communication
    -   `Adafruit_ADXL345_U` - Accelerometer interface
    -   `RCSwitch` - RF transmission
    -   `ArduinoJson` - Data serialization
    -   `Wire` - I2C communication

### **2. Motorcycle Unit Firmware (Arduino)**

-   **Language:** C++ (Arduino)
-   **Libraries:**
    -   `RCSwitch` - RF reception

### **3. Mobile Application**

-   **Language:** Kotlin
-   **Framework:** Android SDK
-   **Key Features:**
    -   Bluetooth connectivity
    -   Real-time data visualization
    -   GPS location tracking
    -   Emergency SOS system
    -   SMS/Call automation
    -   Contact management

------------------------------------------------------------------------

## Installation

### **Prerequisites**

#### Hardware Setup

-   ESP32 DevKit board
-   Arduino Uno board
-   All sensors and components listed above
-   USB cables for programming
-   Soldering equipment (optional)
-   Breadboard and jumper wires

#### Software Requirements

-   Arduino IDE (v1.8.x or higher)
-   ESP32 Board Support (via Board Manager)
-   Required libraries (listed above)
-   Android Studio (for mobile app)
-   Git (for cloning repository)

### **Step 1: Clone Repository**

``` bash
git clone https://github.com/yourusername/protecto-smart-helmet.git
cd protecto-smart-helmet
```

### **Step 2: Install Arduino Libraries**

Open Arduino IDE Tools Manage Libraries, install: - Adafruit ADXL345 -
rc-switch - ArduinoJson (v6.x)

For ESP32 support: - File Preferences Additional Board Manager URLs:
`https://dl.espressif.com/dl/package_esp32_index.json` - Tools Board
Manager Search "ESP32" Install

### **Step 3: Upload Firmware**

#### ESP32 Helmet Unit:

1.  Open `firmware/helmet_unit/helmet_unit.ino`
2.  Select Board: "ESP32 Dev Module"
3.  Select correct COM port
4.  Click Upload

#### Arduino Motorcycle Unit:

1.  Open `firmware/motorcycle_unit/motorcycle_unit.ino`
2.  Select Board: "Arduino Uno"
3.  Select correct COM port
4.  Click Upload

### **Step 4: Install Android App**

``` bash
cd mobile_app
# Open in Android Studio
# Build and install on Android device
```

Or install pre-built APK:

``` bash
adb install protecto.apk
```

------------------------------------------------------------------------

## Wiring Diagrams

### **ESP32 Helmet Unit Connections**

    ESP32 DevKit
     MQ3 Alcohol Sensor
       VCC  3.3V
       GND  GND
       AOUT  GPIO34

     MQ3 LED Indicator
       GPIO33  220  LED+  LED-  GND

     IR Helmet Wear Sensor
       VCC  3.3V
       GND  GND
       OUT  GPIO26

     IR Drowsiness Sensor
       VCC  3.3V
       GND  GND
       OUT  GPIO27

     ADXL345 Accelerometer
       VCC  3.3V
       GND  GND
       SDA  GPIO21
       SCL  GPIO22

     Buzzer
       Positive  GPIO25
       Negative  GND

     RF 433MHz Transmitter
       VCC  3.3V
       GND  GND
       DATA  GPIO17
       ANT  17cm wire antenna

     Battery Voltage Monitor
       Battery+  10k  GPIO35  10k  GND

### **Arduino Motorcycle Unit Connections**

    Arduino Uno
     RF 433MHz Receiver
       VCC  5V
       GND  GND
       DATA  Pin 2 (INT0)
       ANT  17cm wire antenna

     Relay Module (Ignition Control)
       VCC  5V
       GND  GND
       Signal  Pin 8
       COM  Ignition wire (cut)
       NO  Ignition wire (other end)

     Alert Buzzer
       Positive  Pin 7
       Negative  GND

     Power Supply
       Motorcycle 12V  7805 Regulator  5V to VIN

### **Important Notes:**

-   **RF Receiver MUST be on Pin 2 or Pin 3** (interrupt pins)
-   **RF Receiver requires 5V** (not 3.3V)
-   **RF Transmitter uses 3.3V** (not 5V)
-   Add 17cm wire antennas to both RF modules
-   Use voltage divider for battery monitoring

------------------------------------------------------------------------

## Usage

### **Initial Setup**

1.  **Power On Helmet Unit**
    -   LED blinks while initializing
    -   Bluetooth becomes discoverable as "ESP32_Helmet"
2.  **Pair with Android App**
    -   Open Protecto app
    -   Tap "Connect to Helmet"
    -   Select "ESP32_Helmet" from list
    -   Wait for connection confirmation
3.  **Configure Emergency Contacts**
    -   Add emergency contact names and numbers
    -   Set primary emergency contact
    -   Enable SMS/Call permissions
4.  **Power On Motorcycle Unit**
    -   Relay initializes in OFF state (safe)
    -   Status LED blinks slowly
    -   Waits for helmet signals

### **Normal Riding Workflow**

    1. Put on helmet
        IR sensor detects helmet worn 
       
    2. Breathe into MQ3 sensor area
        Alcohol check performed
        LED stays OFF if safe 
       
    3. Motorcycle receives "ALL SAFE" signal
        Relay activates (ignition enabled) 
        Status LED blinks fast
       
    4. Start motorcycle and ride
        Drowsiness monitoring active
        Accident detection active
        GPS tracking active in app
       
    5. App displays real-time data
        Battery level
        Sensor status
        Live location

### **Emergency Scenario**

    Accident Detected (Impact > 20 m/s)
       
    1. Helmet buzzer sounds alarm
    2. RF sends emergency code (9999)
    3. Motorcycle ignition disabled
    4. App triggers SOS:
        Captures GPS location
        Sends SMS to all emergency contacts
        Auto-calls primary contact
        Shows emergency alert screen

------------------------------------------------------------------------

## How It Works

### **RF Communication Protocol**

  ----------------------------------------------------------------------------------
  Signal Code      Meaning              Helmet Status       Motorcycle Action
  ---------------- -------------------- ------------------- ------------------------
  1111             Helmet Not Worn      No helmet detected  Ignition BLOCKED

  2222             Alcohol Detected     Alcohol \>          Ignition BLOCKED
                                        threshold           

  3333             Drowsiness Warning   Eyes closing        Alert rider (ignition
                                        detected            stays ON)

  5555             All Safe             All checks passed   Ignition ALLOWED

  9999             Emergency/Accident   Impact detected     Ignition BLOCKED + SOS
  ----------------------------------------------------------------------------------

### **Safety Decision Logic**

    Priority 1: Accident?
        Yes  Send 9999  Block ignition  Trigger SOS
       
    Priority 2: Helmet worn?
        No  Send 1111  Block ignition
       
    Priority 3: Alcohol detected?
        Yes  Send 2222  Block ignition  LED ON
       
    Priority 4: Drowsy while moving?
        Yes  Send 3333  Alert buzzer (keep ignition ON)
       
    All Safe  Send 5555  Allow ignition

### **Transmission Timing**

-   **Normal Signals:** Every 3 seconds
-   **Accident Signal:** Immediate (sent once)
-   **Bluetooth Data:** Every 1 second
-   **Battery Check:** Every 2 seconds

------------------------------------------------------------------------

## API & Communication

### **Bluetooth JSON Data Format**

``` json
{
  "timestamp": 125430,
  "ignitionAllowed": true,
  "blockReason": "",
  "statusMessage": "All Safe",
  "battery": {
    "voltage": 3.85,
    "percentage": 75,
    "lowBattery": false
  },
  "helmetWorn": true,
  "alcoholLevel": 385,
  "alcoholThreshold": 500,
  "alcoholSafe": true,
  "bikeMoving": false,
  "drowsiness": false,
  "drowsyCount": 0,
  "accident": false,
  "accelerometer": {
    "x": 0.5,
    "y": 1.2,
    "z": 9.8
  },
  "btConnected": true
}
```

### **Bluetooth Commands (App Helmet)**

  Command            Response                  Description
  ------------------ ------------------------- -----------------------------
  `STATUS`           Current JSON data         Get immediate status update
  `RESET_ACCIDENT`   `ACK:ACCIDENT_RESET`      Clear accident flag
  `GET_BATTERY`      `BATTERY:75%,3.85V`       Get battery info
  `GET_MQ3`          `MQ3:385,THRESHOLD:500`   Get alcohol sensor reading
  `TEST_RF`          `ACK:RF_TEST_SENT`        Test RF transmission

------------------------------------------------------------------------

## Safety Features

### **1. Multi-Layer Protection**

-   Hardware-level ignition control (relay)
-   Software validation of all sensors
-   Redundant safety checks
-   Fail-safe defaults (ignition blocked on startup)

### **2. Emergency Response**

-   Automatic accident detection
-   Instant SOS activation
-   GPS location sharing
-   Multi-channel alerts (SMS + Call + App)

### **3. Battery Management**

-   Real-time voltage monitoring
-   Low battery warnings (\< 20%)
-   Automatic power optimization
-   Battery percentage in app

### **4. Data Privacy**

-   Bluetooth data encrypted
-   No cloud storage required
-   Emergency contacts stored locally
-   User-controlled data sharing

### **5. Reliability**

-   Wireless communication backup
-   Timeout protection
-   Signal integrity checking
-   Error handling and recovery

------------------------------------------------------------------------

## Troubleshooting

### **Common Issues**

#### **No RF Communication**

**Problem:** Motorcycle unit not receiving signals

**Solutions:** - Verify RF receiver on Pin 2 (not Pin 11) - Check RF
receiver powered with 5V (not 3.3V) - Add 17cm wire antennas to both
modules - Reduce distance between units (\< 10m for testing) - Check
Serial Monitor for "RF TRANSMITTED" messages

#### **MQ3 Always Shows High Reading**

**Problem:** Alcohol sensor always triggered

**Solutions:** - Check sensor connected to GPIO34 (not GPIO36) - Adjust
threshold in code if needed - Normal range: 380-400, increase threshold
if baseline higher - Allow sensor 5 minutes warmup time

#### **Bluetooth Won't Connect**

**Problem:** App can't find helmet unit

**Solutions:** - Check Bluetooth enabled on phone - Look for
"ESP32_Helmet" in Bluetooth settings - Pair device first in phone
settings - Restart ESP32 and try again - Check Serial Monitor shows
"Bluetooth Ready"

#### **Relay Keeps Turning Off**

**Problem:** Ignition randomly disabled

**Solutions:** - Check helmet unit battery level - Verify RF signals
arriving every 3 seconds - Ensure helmet sensor properly positioned -
Check for loose connections

#### **Drowsiness False Alarms**

**Problem:** Buzzer sounds when not drowsy

**Solutions:** - Adjust IR sensor position - Increase
DROWSY_COUNT_THRESHOLD in code - Check sensor sensitivity - Ensure
proper ambient lighting

### **Debug Mode**

Enable detailed logging:

``` cpp
// In helmet unit code
#define DEBUG_MODE 1

// Shows detailed sensor readings in Serial Monitor
```

------------------------------------------------------------------------
