#include <SPI.h>
#include <mcp2515.h>

struct can_frame canMsg;
MCP2515 mcp2515(53);

// int sensorPin = A1;

void setup() {
  Serial.begin(9600);
  SPI.begin();

  mcp2515.reset();
  mcp2515.setBitrate(CAN_500KBPS, MCP_8MHZ);
  mcp2515.setNormalMode();

  Serial.println("Node C (Second Sensor) Started");
}

void loop() {
//   int sensorValue = analogRead(sensorPin);
  int sensorValue = 1010;
  byte mappedValue = map(sensorValue, 0, 1023, 0, 255);

  canMsg.can_id  = 0x200;   // ❌ LOWER PRIORITY
  canMsg.can_dlc = 1;
  canMsg.data[0] = mappedValue;

  mcp2515.sendMessage(&canMsg);

  Serial.print("Sent Sensor2 value: ");
  Serial.println(mappedValue);

  delay(500);
}
