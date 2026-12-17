# Proyecto 12 · Control por Bluetooth

Envía un 1 o un 0 desde una app Bluetooth en tu celular Android y el ESP32 enciende o apaga el LED.

**Nivel:** 3 · ESP32 conectado · **Tiempo:** 30 min · **Pines:** D2 y GND

▶️ **Simúlalo online (sin hardware):** [https://wokwi.com/projects/483656696832666625](https://wokwi.com/projects/483656696832666625)

## Materiales

- ESP32 DevKit V1
- LED y resistencia 220 Ω
- Protoboard y cables
- Celular Android
- App Serial Bluetooth Terminal

## Conexiones

![Esquema de conexión](esquema.png)

- D2 → Resistencia 220 Ω
- Resistencia → LED pata larga (+)
- LED pata corta (–) → GND

## Antes de subir

Usa un celular Android: el Bluetooth clásico no funciona con iPhone.

## Código

Archivo: [`proyecto_12.ino`](proyecto_12.ino)

```cpp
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
```

## Cómo funciona

1. **Librería y LED.** BluetoothSerial convierte al ESP32 en un puerto serie inalámbrico. El LED va en D2.
2. **Nombre visible.** BT.begin() activa el Bluetooth con el nombre "ESP32-LED": así aparece en tu celular.
3. **¿Llegó algo?.** available() avisa si llegó un dato desde el celular y read() lo lee, letra por letra.
4. **Recibe '1'.** Enciende el LED y le contesta al celular "LED encendido".
5. **Recibe '0'.** Apaga el LED y contesta "LED apagado".

## Errores comunes

- **No aparece en el celular** Busca "ESP32-LED" en los ajustes de Bluetooth y vincúlalo antes de abrir la app.
- **No funciona con iPhone** El ESP32 usa Bluetooth clásico, que el iPhone no admite. Usa un Android.
- **No responde a los comandos** En la app, envía solo 1 o 0, sin espacios.

## En el simulador

El Bluetooth no funciona en el simulador: úsalo para ver el armado y el código. Los cambios están comentados en [`wokwi/sketch.ino`](wokwi/sketch.ino).

---
Del ebook **ESP32 desde Cero** · [@electrodeuna](https://www.youtube.com/@ElectronicaDeUna)
