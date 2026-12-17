# Proyecto 01 · LED parpadeante

El Hola Mundo de la electrónica: un LED que se enciende y apaga cada segundo.

**Nivel:** 1 · Primeros pasos · **Tiempo:** 15 min · **Pines:** D2 y GND

▶️ **Simúlalo online (sin hardware):** [https://wokwi.com/projects/483656240037210113](https://wokwi.com/projects/483656240037210113)

## Materiales

- ESP32 DevKit V1
- Protoboard
- LED rojo 5 mm
- Resistencia 220 Ω
- Cables dupont
- Cable USB de datos

## Conexiones

![Esquema de conexión](esquema.png)

- D2 → Resistencia 220 Ω
- Resistencia → LED pata larga (+)
- LED pata corta (–) → GND

## Código

Archivo: [`proyecto_01.ino`](proyecto_01.ino)

```cpp
// Proyecto 01 - LED parpadeante
const int LED = 2;   // D2 = GPIO 2

void setup() {
  pinMode(LED, OUTPUT);
}

void loop() {
  digitalWrite(LED, HIGH);  // enciende
  delay(1000);              // espera 1 s
  digitalWrite(LED, LOW);   // apaga
  delay(1000);
}
```

## Cómo funciona

1. **Nombre para el pin.** Guardamos el número de pin en una constante: el código se lee mejor y, si cambias de pin, lo cambias en un solo lugar.
2. **setup(): se ejecuta una vez.** Al encender el ESP32 se configura el pin 2 como salida: desde ahí vamos a mandar corriente al LED.
3. **loop(): se repite siempre.** HIGH pone 3,3 V en el pin y el LED se enciende. delay(1000) espera 1 segundo. LOW lo apaga y se vuelve a esperar. Al terminar, loop() arranca de nuevo.

## Errores comunes

- **El LED no enciende** Gíralo: la pata larga (+) va hacia la resistencia y D2; la corta, a GND.
- **No sube el código** Revisa la placa y el puerto en Herramientas. Si se queda en "Connecting...", mantén apretado BOOT.
- **El LED queda siempre prendido** Verifica que esté en D2 y no en 3V3, y que el código haya terminado de subir.

---
Del ebook **ESP32 desde Cero** · [@electrodeuna](https://www.youtube.com/@ElectronicaDeUna)
