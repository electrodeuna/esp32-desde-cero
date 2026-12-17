# Proyecto 05 · Luz nocturna automática

Un sensor de luz LDR detecta la oscuridad y el ESP32 enciende un LED, como las luces de la calle.

**Nivel:** 1 · Primeros pasos · **Tiempo:** 25 min · **Pines:** D35, D2, 3V3 y GND

▶️ **Simúlalo online (sin hardware):** [https://wokwi.com/projects/483656489736763393](https://wokwi.com/projects/483656489736763393)

## Materiales

- ESP32 DevKit V1
- Protoboard
- Fotorresistencia LDR
- Resistencia 10 kΩ
- LED y resistencia 220 Ω
- Cables dupont

## Conexiones

![Esquema de conexión](esquema.png)

- LDR (arriba) → 3V3
- Unión LDR + 10 kΩ → D35
- 10 kΩ (abajo) → GND
- D2 → 220 Ω → LED (+)
- LED (–) → GND

## Antes de subir

Ajusta `UMBRAL` mirando los valores en el monitor serie.

## Código

Archivo: [`proyecto_05.ino`](proyecto_05.ino)

```cpp
// Proyecto 05: Luz nocturna automática
const int LDR = 35;       // D35
const int LED = 2;        // D2
const int UMBRAL = 1500;  // ajusta según tu luz

void setup() {
  pinMode(LED, OUTPUT);
  Serial.begin(115200);
}

void loop() {
  int luz = analogRead(LDR);  // más luz = más alto
  Serial.println(luz);
  if (luz < UMBRAL) {
    digitalWrite(LED, HIGH);  // oscuro: enciende
  } else {
    digitalWrite(LED, LOW);
  }
  delay(200);
}
```

## Cómo funciona

1. **Pines y umbral.** El divisor de la LDR va en D35 y el LED en D2. UMBRAL es el valor que separa "de día" de "de noche".
2. **Preparar.** El LED queda como salida y se abre el monitor serie para ver cuánta luz llega.
3. **Medir la luz.** analogRead() da un número más alto cuanto más luz recibe la LDR. Lo imprimimos para calibrar.
4. **Encender si está oscuro.** Si la lectura queda por debajo del umbral, el LED se enciende. Si no, se apaga.
5. **Pausa.** Mide cinco veces por segundo: suficiente para una luz nocturna.

## Errores comunes

- **Se enciende de día** Mira los valores en el monitor serie y ajusta UMBRAL a un número entre el de día y el de noche.
- **Funciona al revés** La LDR y la resistencia de 10 kΩ están invertidas: la LDR va a 3V3.
- **La lectura no cambia** Revisa que el punto de unión entre la LDR y la resistencia vaya a D35.

## En el simulador

En Wokwi el LDR y su resistencia de 10 kΩ vienen juntos en un módulo y la lectura va invertida. Los cambios están comentados en [`wokwi/sketch.ino`](wokwi/sketch.ino).

---
Del ebook **ESP32 desde Cero** · [@electrodeuna](https://www.youtube.com/@ElectronicaDeUna)
