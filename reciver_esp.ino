#include <SPI.h>
#include <mcp2515.h>

struct can_frame canMsg;
MCP2515 mcp2515(5);   // CS pin (ESP32 GPIO 5)

void setup() {
  Serial.begin(9600);

  // SPI pins for ESP32
  SPI.begin(18, 19, 23, 5); // SCK, MISO, MOSI, CS

  mcp2515.reset();
  mcp2515.setBitrate(CAN_500KBPS, MCP_8MHZ);
  mcp2515.setNormalMode();

  Serial.println("ESP32 CAN Receiver Started");
}

void loop() {

  if (mcp2515.readMessage(&canMsg) == MCP2515::ERROR_OK) {

    Serial.print("Received CAN ID: 0x");
    Serial.println(canMsg.can_id, HEX);

    if (canMsg.can_id == 0x100) {
      Serial.print("Potentiometer Value: ");
      Serial.println(canMsg.data[0]);
    }
    else if (canMsg.can_id == 0x200) {
      Serial.print("Sensor 2 Value: ");
      Serial.println(canMsg.data[0]);
    }
  }
}
