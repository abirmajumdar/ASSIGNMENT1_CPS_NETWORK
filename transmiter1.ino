#include <SPI.h>
#include <mcp2515.h>

struct can_frame canMsg;
MCP2515 mcp2515(53);   // CS pin

// int potPin = A0;

void setup() {
  Serial.begin(9600);
  SPI.begin();

  mcp2515.reset();
  mcp2515.setBitrate(CAN_500KBPS, MCP_8MHZ);
  mcp2515.setNormalMode();

  Serial.println("Node A (Potentiometer) Started");
}

void loop() {
//   int potValue = analogRead(potPin);   // 0–1023
  int potValue = 522;   // 0–1023
  byte mappedValue = map(potValue, 0, 1023, 0, 255);

  canMsg.can_id  = 0x100;   // 🔥 HIGH PRIORITY
  canMsg.can_dlc = 1;
  canMsg.data[0] = mappedValue;

  unsigned long t1 = millis();
  mcp2515.sendMessage(&canMsg);
  unsigned long t2 = millis();

  Serial.print("Sent POT value: ");
  Serial.print(mappedValue);
  Serial.print("  Latency approx: ");
  Serial.print(t2 - t1);
  Serial.println(" ms");

  delay(500);
}
