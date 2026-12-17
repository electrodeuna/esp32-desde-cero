# Proyecto 04 · Regulador de brillo

Un potenciómetro controla el brillo de un LED, como el dimmer de una lámpara.

**Nivel:** 1 · Primeros pasos · **Tiempo:** 25 min · **Pines:** D34, D2, 3V3 y GND

▶️ **Simúlalo online (sin hardware):** [https://wokwi.com/projects/483656455641257985](https://wokwi.com/projects/483656455641257985)

## Materiales

- ESP32 DevKit V1
- Protoboard
- Potenciómetro 10 kΩ
- LED rojo y resistencia 220 Ω
- Cables dupont
- Cable USB de datos

## Conexiones

![Esquema de conexión](esquema.png)

- Pot. izquierda → GND
- Pot. centro → D34
- Pot. derecha → 3V3 (nunca a 5 V)
- D2 → 220 Ω → LED (+)
- LED (–) → GND

## Código

Archivo: [`proyecto_04.ino`](proyecto_04.ino)

```cpp
// Proyecto 04: Regulador de brillo
const int POT = 34;   // D34
const int LED = 2;    // D2

void setup() {
  Serial.begin(115200);
}

void loop() {
  int lectura = analogRead(POT);  // 0 a 4095
  int brillo = map(lectura, 0, 4095, 0, 255);
  analogWrite(LED, brillo);       // PWM
  Serial.println(lectura);
  delay(20);
}
```

## Cómo funciona

1. **Entrada y salida.** El potenciómetro va en D34 (entrada analógica) y el LED en D2.
2. **Monitor serie.** Serial.begin(115200) abre la comunicación con la computadora para ver los valores en el monitor serie.
3. **Leer el potenciómetro.** analogRead() devuelve un número entre 0 y 4095 según la posición de la perilla.
4. **Convertir y aplicar.** map() pasa ese rango a 0–255, que es lo que acepta analogWrite(). PWM prende y apaga el LED muy rápido para regular el brillo.
5. **Mostrar y esperar.** Imprime la lectura y espera 20 ms antes de volver a leer.

## Errores comunes

- **El brillo no cambia** El cable central del potenciómetro tiene que ir a D34.
- **Siempre lee 0 o 4095** Revisa que los extremos del potenciómetro estén en 3V3 y GND, no los dos en el mismo lado.
- **Error con analogWrite** Actualiza el paquete "esp32" en el Gestor de placas a la última versión.

---
Del ebook **ESP32 desde Cero** · [@electrodeuna](https://www.youtube.com/@ElectronicaDeUna)
