# Proyecto 02 · Semáforo

Recrea un semáforo real: rojo, verde y amarillo encendiéndose en orden y con sus tiempos.

**Nivel:** 1 · Primeros pasos · **Tiempo:** 20 min · **Pines:** D25, D26, D27 y GND

▶️ **Simúlalo online (sin hardware):** [https://wokwi.com/projects/483656391238753281](https://wokwi.com/projects/483656391238753281)

## Materiales

- ESP32 DevKit V1
- Protoboard
- LED rojo, amarillo y verde
- Tres resistencias 220 Ω
- Cables dupont
- Cable USB de datos

## Conexiones

![Esquema de conexión](esquema.png)

- D27 → 220 Ω → LED rojo (+)
- D26 → 220 Ω → LED amarillo (+)
- D25 → 220 Ω → LED verde (+)
- LEDs (–) → GND común

## Código

Archivo: [`proyecto_02.ino`](proyecto_02.ino)

```cpp
// Proyecto 02: Semáforo
const int ROJO = 27;
const int AMARILLO = 26;
const int VERDE = 25;

void setup() {
  pinMode(ROJO, OUTPUT);
  pinMode(AMARILLO, OUTPUT);
  pinMode(VERDE, OUTPUT);
}

// Enciende un LED "ms" milisegundos
void luz(int pin, int ms) {
  digitalWrite(pin, HIGH);
  delay(ms);
  digitalWrite(pin, LOW);
}

void loop() {
  luz(ROJO, 5000);
  luz(VERDE, 4000);
  luz(AMARILLO, 1000);
}
```

## Cómo funciona

1. **Un pin por color.** Cada LED tiene su propio pin: rojo en D27, amarillo en D26 y verde en D25.
2. **Los tres como salida.** En setup() se configuran los tres pines como salidas, una sola vez al arrancar.
3. **Una función propia.** luz() enciende un pin, espera los milisegundos que le pases y lo apaga. La escribimos una vez y la usamos tres veces.
4. **El ciclo del semáforo.** Rojo 5 s, verde 4 s y amarillo 1 s. Cambia esos números para ajustar los tiempos.

## Errores comunes

- **Un color no enciende** Revisa su resistencia y que la pata larga del LED vaya hacia el pin.
- **Los colores están cambiados** Fíjate que cada LED esté en el pin que dice el código (27, 26 y 25).
- **Error: 'luz' was not declared** La función luz() tiene que estar escrita antes de loop(), tal como en el código.

---
Del ebook **ESP32 desde Cero** · [@electrodeuna](https://www.youtube.com/@ElectronicaDeUna)
