// Proyecto 12: Control por Bluetooth
#include <BluetoothSerial.h>

BluetoothSerial BT;
const int LED = 2;   // D2

void setup() {
  pinMode(LED, OUTPUT);
  BT.begin("ESP32-LED");   // nombre visible
}

void loop() {
  if (BT.available()) {
    char c = BT.read();
    if (c == '1') {
      digitalWrite(LED, HIGH);
      BT.println("LED encendido");
    }
    if (c == '0') {
      digitalWrite(LED, LOW);
      BT.println("LED apagado");
    }
  }
}
