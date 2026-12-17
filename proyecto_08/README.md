# Proyecto 08 · Sensor de estacionamiento

Un sensor ultrasónico mide la distancia y un buzzer avisa cada vez más rápido, como en los autos modernos.

**Nivel:** 2 · Sensores y actuadores · **Tiempo:** 35 min · **Pines:** D19, D18, D26, VIN y GND

▶️ **Simúlalo online (sin hardware):** [https://wokwi.com/projects/483656557804040193](https://wokwi.com/projects/483656557804040193)

## Materiales

- ESP32 DevKit V1
- Sensor HC-SR04
- Resistencias 1 kΩ y 2 kΩ
- Buzzer activo
- Protoboard y cables

## Conexiones

![Esquema de conexión](esquema.png)

- VCC → VIN (5 V)
- Trig → D19
- Echo → 1 kΩ → D18
- D18 → 2 kΩ → GND
- GND → GND
- Buzzer + → D26
- Buzzer – → GND

## Código

Archivo: [`proyecto_08.ino`](proyecto_08.ino)

```cpp
// Proyecto 08: Sensor de estacionamiento
const int TRIG = 19;    // D19
const int ECHO = 18;    // D18 (con divisor)
const int BUZZER = 26;  // D26

void setup() {
  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);
  pinMode(BUZZER, OUTPUT);
  Serial.begin(115200);
}

float medirCm() {
  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG, LOW);
  long t = pulseIn(ECHO, HIGH, 30000);
  return t * 0.0343 / 2;
}

void loop() {
  float cm = medirCm();
  Serial.println(cm);
  if (cm > 0 && cm < 50) {
    int pausa = map(cm, 0, 50, 50, 500);
    digitalWrite(BUZZER, HIGH);
    delay(50);
    digitalWrite(BUZZER, LOW);
    delay(pausa);         // más cerca = más rápido
  } else {
    delay(200);
  }
}
```

## Cómo funciona

1. **Pines.** TRIG dispara el sensor, ECHO recibe el eco (por el divisor de tensión) y el buzzer avisa.
2. **Preparar.** TRIG y buzzer son salidas; ECHO es entrada.
3. **Disparar el ultrasonido.** Un pulso de 10 microsegundos en TRIG hace que el sensor emita un sonido que no escuchamos.
4. **Medir la distancia.** pulseIn() mide cuánto tarda en volver el eco. El sonido recorre 0,0343 cm por microsegundo y hace ida y vuelta: por eso se divide por 2.
5. **Medir y mostrar.** Llamamos a medirCm() y mostramos los centímetros en el monitor serie.
6. **Pitar más rápido.** Entre 0 y 50 cm, map() convierte la distancia en una pausa: más cerca, menos espera entre pitidos.
7. **Lejos: silencio.** Si no hay nada cerca, solo esperamos y volvemos a medir.

## Errores comunes

- **Siempre mide 0** Revisa TRIG en D19 y ECHO en D18, y que el sensor esté alimentado con VIN (5 V).
- **Distancias raras** Apunta a una superficie plana y dura: telas y ángulos absorben el sonido.
- **ECHO sin divisor** No conectes ECHO directo: sus 5 V pueden dañar el pin. Usa las resistencias de 1 kΩ y 2 kΩ.

---
Del ebook **ESP32 desde Cero** · [@electrodeuna](https://www.youtube.com/@ElectronicaDeUna)
