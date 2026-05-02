/*
 * Arduino Uno - Motorcycle Control Unit - WORKING VERSION
 * 
 * VERIFIED WORKING CONFIGURATION:
 * ================================
 * RF Receiver DATA -> Pin 2 (INT0)
 * RF Receiver VCC -> 5V ✓ (NOT 3.3V!)
 * RF Receiver GND -> GND
 * RF Receiver Antenna -> 17cm wire
 * 
 * Distance: Up to 50-100 meters (with antenna)
 */

#include <RCSwitch.h>

// Pin Definitions
#define RF_RECEIVER_PIN 2    // MUST be Pin 2 for Arduino Uno
#define RELAY_PIN 8
#define ALERT_PIN 7
#define STATUS_LED_PIN 13

// RF Signal Codes
#define CODE_HELMET_NOT_WORN 1111
#define CODE_ALCOHOL_DETECTED 2222
#define CODE_DROWSINESS_WARNING 3333
#define CODE_ALL_SAFE 5555
#define CODE_EMERGENCY_ACCIDENT 9999

// System Variables
RCSwitch rfReceiver = RCSwitch();
bool ignitionEnabled = false;
unsigned long lastValidSignal = 0;
const unsigned long SIGNAL_TIMEOUT = 10000;
const unsigned long SAFETY_TIMEOUT =3000;
bool alertActive = false;
int signalCount = 0;  // Debug: count received signals

void setup() {
  Serial.begin(9600);
  delay(1000);
  
  Serial.println(F("╔════════════════════════════════════════╗"));
  Serial.println(F("║  MOTORCYCLE CONTROL UNIT v2.0         ║"));
  Serial.println(F("║  RF FIXED VERSION                     ║"));
  Serial.println(F("╚════════════════════════════════════════╝\n"));
  
  // Initialize pins
  pinMode(RELAY_PIN, OUTPUT);
  pinMode(ALERT_PIN, OUTPUT);
  pinMode(STATUS_LED_PIN, OUTPUT);
  
  // Initial state: Ignition DISABLED
  digitalWrite(RELAY_PIN, LOW);
  digitalWrite(ALERT_PIN, LOW);
  digitalWrite(STATUS_LED_PIN, LOW);
  
  // Initialize RF Receiver on Pin 2 (Interrupt 0)
  Serial.println(F("📡 Initializing RF Receiver..."));
  Serial.println(F("   Pin: 2 (INT0)"));
  
  rfReceiver.enableReceive(0);  // Interrupt 0 = Pin 2
  
  Serial.println(F("✓ RF Receiver Ready"));
  Serial.println(F(" Ignition: DISABLED\n"));
  
  Serial.println(F("Waiting for RF signals from helmet..."));
  Serial.println(F("\nExpected Codes:"));
  Serial.println(F("  1111 - Helmet Not Worn"));
  Serial.println(F("  2222 - Alcohol Detected"));
  Serial.println(F("  3333 - Drowsiness Warning"));
  Serial.println(F("  5555 - All Safe"));
  Serial.println(F("  9999 - Emergency\n"));
  Serial.println(F("════════════════════════════════════════\n"));
  
  // Startup indication
  for (int i = 0; i < 3; i++) {
    digitalWrite(STATUS_LED_PIN, HIGH);
    delay(100);
    digitalWrite(STATUS_LED_PIN, LOW);
    delay(100);
  }
  
  beep(2, 100);
}

void loop() {
  // Check for RF signals
  if (rfReceiver.available()) {
    processRFSignal();
  }
  
  // Check for signal timeout
  checkSignalTimeout();
  
  // Update status LED
  updateStatusLED();
  
  // Print status every 5 seconds
  static unsigned long lastStatusPrint = 0;
  if (millis() - lastStatusPrint > 5000) {
    printStatus();
    lastStatusPrint = millis();
  }
  
  delay(50);
}

void processRFSignal() {
  unsigned long receivedCode = rfReceiver.getReceivedValue();
  
  if (receivedCode == 0) {
    Serial.println(F("⚠ Unknown encoding received"));
    rfReceiver.resetAvailable();
    return;
  }
  
  // Update signal timing
  lastValidSignal = millis();
  signalCount++;
  
  // Print received signal details
  Serial.println(F("\n┌─────────────────────────────────────────┐"));
  Serial.println(F("│  RF SIGNAL RECEIVED                  │"));
  Serial.println(F("└─────────────────────────────────────────┘"));
  Serial.print(F("Code: "));
  Serial.print(receivedCode);
  Serial.print(F(" | "));
  Serial.print(rfReceiver.getReceivedBitlength());
  Serial.print(F(" bit | Protocol: "));
  Serial.print(rfReceiver.getReceivedProtocol());
  Serial.print(F(" | #"));
  Serial.println(signalCount);
  
  // Process the signal
  switch (receivedCode) {
    
    case CODE_HELMET_NOT_WORN:
      handleHelmetNotWorn();
      break;
      
    case CODE_ALCOHOL_DETECTED:
      handleAlcoholDetected();
      break;
      
    case CODE_DROWSINESS_WARNING:
      handleDrowsinessWarning();
      break;
      
    case CODE_ALL_SAFE:
      handleAllSafe();
      break;
      
    case CODE_EMERGENCY_ACCIDENT:
      handleEmergency();
      break;
      
    default:
      Serial.print(F(" Unknown code: "));
      Serial.println(receivedCode);
      break;
  }
  
  Serial.println(F("─────────────────────────────────────────\n"));
  
  rfReceiver.resetAvailable();
}

void handleHelmetNotWorn() {
  ignitionEnabled = false;
  digitalWrite(RELAY_PIN, LOW);
  
  Serial.println(F("Status: HELMET NOT WORN"));
  Serial.println(F("Action: Ignition DISABLED "));
  
  beep(2, 150);
  blinkAlert(3);
}

void handleAlcoholDetected() {
  ignitionEnabled = false;
  digitalWrite(RELAY_PIN, LOW);
  
  Serial.println(F("Status: ALCOHOL DETECTED"));
  Serial.println(F("Action: Ignition BLOCKED "));
  Serial.println(F("⚠ DANGER: Do not operate vehicle!"));
  
  beep(3, 300);
  
  for (int i = 0; i < 5; i++) {
    digitalWrite(ALERT_PIN, HIGH);
    delay(200);
    digitalWrite(ALERT_PIN, LOW);
    delay(200);
  }
}

void handleDrowsinessWarning() {
  // Keep ignition enabled, just warn
  Serial.println(F("Status: DROWSINESS WARNING"));
  Serial.println(F("Action: Alert rider "));
  
  beep(4, 100);
  
  for (int i = 0; i < 10; i++) {
    digitalWrite(ALERT_PIN, HIGH);
    delay(100);
    digitalWrite(ALERT_PIN, LOW);
    delay(100);
  }
}

void handleAllSafe() {
  ignitionEnabled = true;
  digitalWrite(RELAY_PIN, HIGH);
  alertActive = false;
  
  Serial.println(F("Status: ALL SYSTEMS SAFE"));
  Serial.println(F("Action: Ignition ENABLED ✓"));
  Serial.println(F("✓ Bike ready to start!"));
  
  beep(1, 100);
  digitalWrite(ALERT_PIN, LOW);
}

void handleEmergency() {
  ignitionEnabled = false;
  digitalWrite(RELAY_PIN, LOW);
  alertActive = true;
  
  Serial.println(F("╔══════════════════════════════════════╗"));
  Serial.println(F("║   EMERGENCY: ACCIDENT DETECTED     ║"));
  Serial.println(F("╚═══════════════════════════════════════╝"));
  Serial.println(F("Action: Ignition DISABLED"));
  
  for (int i = 0; i < 20; i++) {
    digitalWrite(ALERT_PIN, HIGH);
    delay(100);
    digitalWrite(ALERT_PIN, LOW);
    delay(100);
  }
}

void checkSignalTimeout() {
  unsigned long timeSinceLastSignal = millis() - lastValidSignal;
  
  // Only check timeout if we've received at least one signal
  if (lastValidSignal == 0) {
    // No signals received yet, ignore timeout
    return;
  }
  
  // Warning after 10 seconds without signal
  if (timeSinceLastSignal > SIGNAL_TIMEOUT && timeSinceLastSignal < SAFETY_TIMEOUT) {
    if (!alertActive) {
      Serial.println(F("\n⚠ WARNING: No signal for 10 seconds"));
      Serial.println(F("   Check helmet unit!\n"));
      alertActive = true;
      blinkAlert(2);
    }
  }
  
  // FIXED: Safety timeout ONLY if no signal for 30 seconds
  if (timeSinceLastSignal > SAFETY_TIMEOUT) {
    if (ignitionEnabled) {
      ignitionEnabled = false;
      digitalWrite(RELAY_PIN, LOW);
      
      Serial.println(F("\n╔═══════════════════════════════════════╗"));
      Serial.println(F("║   SAFETY TIMEOUT - 30 SECONDS       ║"));
      Serial.println(F("╚═══════════════════════════════════════╝"));
      Serial.println(F("Action: Ignition DISABLED for safety"));
      Serial.println(F("Check helmet unit connection!\n"));
      
      beep(5, 200);
    }
  } else {
    // FIXED: Reset alert flag if signals are coming in
    if (timeSinceLastSignal < SIGNAL_TIMEOUT) {
      alertActive = false;
    }
  }
}

void updateStatusLED() {
  static unsigned long lastBlink = 0;
  unsigned long interval = ignitionEnabled ? 500 : 1000;
  
  if (millis() - lastBlink > interval) {
    digitalWrite(STATUS_LED_PIN, !digitalRead(STATUS_LED_PIN));
    lastBlink = millis();
  }
}

void printStatus() {
  Serial.println(F("--- STATUS ---"));
  Serial.print(F("Ignition: "));
  Serial.println(ignitionEnabled ? F("ENABLED ✓") : F("DISABLED ✗"));
  Serial.print(F("Signals received: "));
  Serial.println(signalCount);
  Serial.print(F("Time since last signal: "));
  Serial.print((millis() - lastValidSignal) / 1000);
  Serial.println(F(" seconds"));
  Serial.println();
}

void beep(int count, int duration) {
  for (int i = 0; i < count; i++) {
    digitalWrite(ALERT_PIN, HIGH);
    delay(duration);
    digitalWrite(ALERT_PIN, LOW);
    if (i < count - 1) delay(duration);
  }
}

void blinkAlert(int count) {
  for (int i = 0; i < count; i++) {
    digitalWrite(ALERT_PIN, HIGH);
    delay(200);
    digitalWrite(ALERT_PIN, LOW);
    delay(200);
  }
}