# Proyecto 09 · Servo con potenciómetro

Gira la perilla y el servomotor copia el movimiento, de 0 a 180 grados.

**Nivel:** 2 · Sensores y actuadores · **Tiempo:** 30 min · **Pines:** D13, D34, VIN, 3V3 y GND

▶️ **Simúlalo online (sin hardware):** [https://wokwi.com/projects/483656595691195393](https://wokwi.com/projects/483656595691195393)

## Materiales

- ESP32 DevKit V1
- Servo SG90
- Potenciómetro 10 kΩ
- Protoboard
- Cables dupont

## Conexiones

![Esquema de conexión](esquema.png)

- Servo señal (naranja) → D13
- Servo – (marrón) → GND
- Servo + (rojo) → VIN (5 V)
- Pot. centro → D34
- Pot. extremos → GND y 3V3

## Librerías

Instálalas desde **Programa → Incluir librería → Administrar bibliotecas**:

- ESP32Servo

## Código

Archivo: [`proyecto_09.ino`](proyecto_09.ino)

```cpp
// Proyecto 09: Servo con potenciómetro
#include <ESP32Servo.h>

Servo servo;
const int POT = 34;     // D34
const int SERVO = 13;   // D13

void setup() {
  servo.attach(SERVO);
}

void loop() {
  int lectura = analogRead(POT);   // 0 a 4095
  int angulo = map(lectura, 0, 4095, 0, 180);
  servo.write(angulo);
  delay(15);
}
```

## Cómo funciona

1. **Librería del servo.** ESP32Servo genera la señal que entiende el servo.
2. **Objeto y pines.** Creamos el servo y definimos el potenciómetro en D34 y la señal del servo en D13.
3. **Conectar el servo.** attach() le dice a la librería en qué pin está el cable de señal (naranja).
4. **Leer y convertir.** La perilla da de 0 a 4095 y map() lo pasa a un ángulo de 0 a 180 grados.
5. **Mover.** write() lleva el servo a ese ángulo. Una pausa de 15 ms le da tiempo a moverse.

## Errores comunes

- **El servo tiembla** Aliméntalo desde VIN (5 V) y une su GND con el del ESP32.
- **Error: ESP32Servo.h** Instala la librería "ESP32Servo" desde el Gestor de librerías.
- **El ESP32 se reinicia** El servo pide mucha corriente: usa un buen cable USB o una fuente de 5 V aparte.

---
Del ebook **ESP32 desde Cero** · [@electrodeuna](https://www.youtube.com/@ElectronicaDeUna)
