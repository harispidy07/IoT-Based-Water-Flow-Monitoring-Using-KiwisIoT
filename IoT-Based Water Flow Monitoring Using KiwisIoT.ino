#include <ESP8266WiFi.h>
#include <KiwisIoT.h>

// Wi-Fi Credentials
const char* ssid = "YOUR_WIFI_NAME";
const char* pass = "YOUR_WIFI_PASSWORD";

// KiwisIoT Topic ID
const char* topic = "YOUR_TOPIC_ID";

// KiwisIoT Object
KiwisIoT kiwisiot(ssid, pass, topic);

// YF-S201 Water Flow Sensor
#define FLOW_SENSOR_PIN D2

// Calibration Factor
// Nominal YF-S201 value
const float calibrationFactor = 7.5;

// Timing
unsigned long lastCalculationTime = 0;
unsigned long lastSendTime = 0;

const unsigned long calculationInterval = 1000;
const unsigned long sendInterval = 5000;

// Pulse Counter
volatile unsigned long pulseCount = 0;

// Water Flow Data
float flowRate = 0.0;
float totalLitres = 0.0;

void ICACHE_RAM_ATTR pulseCounter() {
  pulseCount++;
}

void setup() {

  Serial.begin(115200);

  pinMode(FLOW_SENSOR_PIN, INPUT_PULLUP);

  // Attach interrupt
  attachInterrupt(
    digitalPinToInterrupt(FLOW_SENSOR_PIN),
    pulseCounter,
    FALLING
  );

  // Initialize KiwisIoT
  kiwisiot.begin();

  Serial.println("Water Flow Monitoring Started");
}

void calculateWaterFlow() {

  unsigned long pulses;

  // Safely read and reset pulse counter
  noInterrupts();
  pulses = pulseCount;
  pulseCount = 0;
  interrupts();

  // Calculate flow rate in L/min
  flowRate =
      ((float)pulses / calibrationFactor);

  // Calculate total water consumption
  // Nominal 450 pulses per litre
  totalLitres += ((float)pulses / 450.0);

  // Display pulse count
  Serial.print("Pulse Count: ");
  Serial.println(pulses);

  // Display flow rate
  Serial.print("Water Flow Rate: ");
  Serial.print(flowRate, 2);
  Serial.println(" L/min");

  // Display total consumption
  Serial.print("Total Water Consumption: ");
  Serial.print(totalLitres, 3);
  Serial.println(" L");
}

void sendToKiwisIoT() {

  // Channel 0: Water Flow Rate
  kiwisiot.send("0", flowRate);

  // Channel 1: Total Water Consumption
  kiwisiot.send("1", totalLitres);

  Serial.println("Data Sent to KiwisIoT");
}

void loop() {

  // Maintain KiwisIoT communication
  kiwisiot.run();

  unsigned long currentMillis = millis();

  // Calculate flow every second
  if (currentMillis - lastCalculationTime >= calculationInterval) {

    lastCalculationTime = currentMillis;

    calculateWaterFlow();
  }

  // Send data every five seconds
  if (currentMillis - lastSendTime >= sendInterval) {

    lastSendTime = currentMillis;

    sendToKiwisIoT();
  }
}