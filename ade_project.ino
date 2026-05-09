#include <SPI.h>

// Ορισμός Pins
#define CS_PIN 10
#define CLK_OUT_PIN 42 // Το pin που θα δώσει το ρολόι στο ADE

void setup() {
  Serial.begin(115200);

  // 1. Παραγωγή ρολογιού 10MHz για το ADE7758
  // Χρήση του LEDC για PWM υψηλής συχνότητας
  ledcSetup(0, 10000000, 1); // Channel 0, 10MHz, 1-bit resolution
  ledcAttachPin(CLK_OUT_PIN, 0);
  ledcWrite(0, 1); // 50% duty cycle

  
// 2. Αρχικοποίηση SPI
  // SPI.begin(SCLK, MISO, MOSI, SS)
  SPI.begin(12, 13, 11, CS_PIN);
  pinMode(CS_PIN, OUTPUT);
  digitalWrite(CS_PIN, HIGH);

  delay(500); // Χρόνος να σταθεροποιηθεί το ADE
  Serial.println("--- ADE7758 Communication Test ---");
}

void loop() {
  // Διάβασμα του OPMODE Register (Address 0x13)
  // Στο ADE7758, για ανάγνωση στέλνουμε τη διεύθυνση (MSB = 0)
  
  digitalWrite(CS_PIN, LOW);
  SPI.transfer(0x13);          // Στέλνουμε τη διεύθυνση
  byte result = SPI.transfer(0x00); // Διαβάζουμε την απάντηση
  digitalWrite(CS_PIN, HIGH);

  Serial.print("Reading OPMODE Register (Expected ~0x04): 0x");
  if (result < 16) Serial.print("0");
  Serial.println(result, HEX);

  if (result == 0x04) {
    Serial.println("SUCCESS: ESP32-S3 is talking to ADE7758!");
  } else if (result == 0xFF || result == 0x00) {
    Serial.println("ERROR: Check wiring or Clock signal.");
  }

  delay(2000);
}