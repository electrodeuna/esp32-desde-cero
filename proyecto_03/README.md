# Proyecto 03 · Botón y LED

Presiona un pulsador y el LED se enciende: el ESP32 empieza a leer el mundo exterior.

**Nivel:** 1 · Primeros pasos · **Tiempo:** 20 min · **Pines:** D4, D2 y GND

▶️ **Simúlalo online (sin hardware):** [https://wokwi.com/projects/483656423954331649](https://wokwi.com/projects/483656423954331649)

## Materiales

- ESP32 DevKit V1
- Protoboard
- Pulsador
- LED azul y resistencia 220 Ω
- Cables dupont
- Cable USB de datos

## Conexiones

![Esquema de conexión](esquema.png)

- D4 → Pulsador
- Pulsador (pata en diagonal) → GND
- D2 → 220 Ω → LED (+)
- LED (–) → GND

## Código

Archivo: [`proyecto_03.ino`](proyecto_03.ino)

```cpp
// Proyecto 03: Botón y LED
const int BOTON = 4;   // D4
const int LED = 2;     // D2

void setup() {
  pinMode(BOTON, INPUT_PULLUP);
  pinMode(LED, OUTPUT);
}

void loop() {
  // Presionado = LOW
  if (digitalRead(BOTON) == LOW) {
    digitalWrite(LED, HIGH);
  } else {
    digitalWrite(LED, LOW);
  }
}
```

## Cómo funciona

1. **Pines del botón y del LED.** El pulsador va en D4 y el LED en D2.
2. **INPUT_PULLUP.** Activa una resistencia interna que mantiene el pin en HIGH. Por eso el botón solo necesita ir a GND, sin resistencia externa.
3. **Leer y decidir.** digitalRead() lee el botón. Si está presionado vale LOW (lo une a GND) y el LED se enciende; si no, se apaga.

## Errores comunes

- **El LED queda siempre encendido** El pulsador está girado: sus patas deben cruzar el canal central de la protoboard.
- **Funciona al revés** Con INPUT_PULLUP, presionado se lee LOW. Revisa que la comparación sea == LOW.
- **El LED parpadea solo** Falta el cable de la otra pata del botón a GND: el pin queda flotando.

---
Del ebook **ESP32 desde Cero** · [@electrodeuna](https://www.youtube.com/@ElectronicaDeUna)
