# Proyecto 07 · Alarma con sensor PIR

Un sensor PIR detecta movimiento en la habitación y un buzzer da la alarma.

**Nivel:** 2 · Sensores y actuadores · **Tiempo:** 30 min · **Pines:** D27, D26, VIN y GND

▶️ **Simúlalo online (sin hardware):** [https://wokwi.com/projects/483656520735821825](https://wokwi.com/projects/483656520735821825)

## Materiales

- ESP32 DevKit V1
- Sensor PIR HC-SR501
- Buzzer activo
- Protoboard
- Cables dupont

## Conexiones

![Esquema de conexión](esquema.png)

- PIR + → VIN (5 V)
- PIR OUT → D27
- PIR – → GND
- Buzzer + → D26
- Buzzer – → GND

## Código

Archivo: [`proyecto_07.ino`](proyecto_07.ino)

```cpp
// Proyecto 07: Alarma con sensor PIR
const int PIR = 27;     // D27
const int BUZZER = 26;  // D26

void setup() {
  pinMode(PIR, INPUT);
  pinMode(BUZZER, OUTPUT);
  Serial.begin(115200);
  Serial.println("Calibrando PIR...");
  delay(30000);         // 30 s para estabilizar
}

void loop() {
  if (digitalRead(PIR) == HIGH) {
    Serial.println("¡Movimiento!");
    for (int i = 0; i < 5; i++) {
      digitalWrite(BUZZER, HIGH);
      delay(200);
      digitalWrite(BUZZER, LOW);
      delay(200);
    }
  }
  delay(100);
}
```

## Cómo funciona

1. **Pines.** La salida del PIR entra por D27 y el buzzer está en D26.
2. **Preparar y calibrar.** El PIR es entrada y el buzzer, salida. Esperamos 30 segundos para que el sensor se estabilice antes de vigilar.
3. **¿Hay movimiento?.** Cuando el PIR detecta movimiento pone su salida en HIGH y avisamos en el monitor serie.
4. **Cinco pitidos.** El for repite 5 veces: buzzer encendido 200 ms y apagado 200 ms.
5. **Volver a mirar.** Una pausa corta y loop() vuelve a revisar el sensor.

## Errores comunes

- **Suena todo el tiempo** Espera los 30 s de calibración y baja la perilla de sensibilidad del PIR.
- **Nunca detecta** El PIR va a VIN (5 V), no a 3V3. Revisa que OUT llegue a D27.
- **El buzzer no suena** Usa un buzzer activo y respeta la polaridad: + a D26, – a GND.

## En el simulador

En Wokwi la calibración del PIR dura 3 s en vez de 30 s. Los cambios están comentados en [`wokwi/sketch.ino`](wokwi/sketch.ino).

---
Del ebook **ESP32 desde Cero** · [@electrodeuna](https://www.youtube.com/@ElectronicaDeUna)
